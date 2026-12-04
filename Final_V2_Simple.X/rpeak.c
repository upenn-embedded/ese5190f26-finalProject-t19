#include "rpeak.h"

#include "config.h"

#define FS EVE_SAMPLE_RATE_HZ
#define MWI_LEN 38u  // 150 ms window
#define REFRACTORY 50u  // 200 ms, no second beat allowed in this time
#define LEARN_LEN 500u  // spend the first 2 s learning the signal level
#define RELEARN 750u
#define T_WAVE 90u
#define RR_AVG 8u
#define MAX_RR_MS 3000u

#define MIN_LEARNED_PEAK 20000ul

#define R_SEARCH_NEAR 20u
#define R_SEARCH_FAR 60u

#define H8 8u
#define H64 64u

static uint8_t pos;
static uint16_t x_hist[H8];
static uint16_t box_hist[H8];
static uint16_t lp_hist[H64];
static int16_t bp_hist[H8];
static uint16_t raw_hist[H64];
static uint16_t box_sum;
static uint16_t lp_sum;
static uint32_t lp_sum32;

static uint32_t sq_ring[MWI_LEN];
static uint8_t sq_pos;
static uint32_t mwi_sum;
static uint32_t mwi_prev1, mwi_prev2;

static bool have_index;
static uint32_t last_index;

static uint16_t learn_count;
static uint32_t learn_max;
static uint32_t learn_sum;
static int32_t spk;
static int32_t npk;
static int32_t last_qrs_peak;
static uint32_t last_event;

static bool have_r;
static uint32_t last_r;
static uint16_t rr[RR_AVG];
static uint8_t rr_n;

static void settle_filters(uint16_t v) {
    for (uint8_t k = 0; k < H8; k++) {
        x_hist[k] = v;
        box_hist[k] = (uint16_t)(6u * v);
        bp_hist[k] = 0;
    }
    for (uint8_t k = 0; k < H64; k++) {
        lp_hist[k] = (uint16_t)(36u * v);
        raw_hist[k] = v;
    }
    box_sum = (uint16_t)(6u * v);
    lp_sum = (uint16_t)(36u * v);
    lp_sum32 = 32ul * 36ul * v;
    for (uint8_t k = 0; k < MWI_LEN; k++) {
        sq_ring[k] = 0;
    }
    sq_pos = 0;
    mwi_sum = mwi_prev1 = mwi_prev2 = 0;
}

static void restart_rate(void) {
    have_r = false;
    rr_n = 0;
}

static void start_learning(void) {
    learn_count = 0;
    learn_max = 0;
    learn_sum = 0;
}

void rpeak_init(void) {
    have_index = false;
    spk = npk = 0;
    start_learning();
    restart_rate();
}

static uint32_t filter(uint16_t x) {
    pos++;

    box_sum = (uint16_t)(box_sum + x - x_hist[(uint8_t)(pos - 6u) & (H8 - 1u)]);  // low-pass filter: two 6-point moving sums
    x_hist[pos & (H8 - 1u)] = x;
    lp_sum = (uint16_t)(lp_sum + box_sum - box_hist[(uint8_t)(pos - 6u) & (H8 - 1u)]);
    box_hist[pos & (H8 - 1u)] = box_sum;

    lp_sum32 = lp_sum32 + lp_sum - lp_hist[(uint8_t)(pos - 32u) & (H64 - 1u)];
    lp_hist[pos & (H64 - 1u)] = lp_sum;
    int32_t hp = 32l * (int32_t)lp_hist[(uint8_t)(pos - 16u) & (H64 - 1u)] - (int32_t)lp_sum32;  // high-pass filter: delayed sample minus the 32-point average

    int16_t bp = (int16_t)(hp / 1024);
    bp_hist[pos & (H8 - 1u)] = bp;

    int16_t d = (int16_t)(2 * bp + bp_hist[(uint8_t)(pos - 1u) & (H8 - 1u)] - bp_hist[(uint8_t)(pos - 3u) & (H8 - 1u)] - 2 * bp_hist[(uint8_t)(pos - 4u) & (H8 - 1u)]);  // 5-point derivative
    uint32_t sq = (uint32_t)((int32_t)d * d);  // square it

    mwi_sum = mwi_sum + sq - sq_ring[sq_pos];
    sq_ring[sq_pos] = sq;
    sq_pos = (uint8_t)(sq_pos + 1u == MWI_LEN ? 0u : sq_pos + 1u);

    raw_hist[pos & (H64 - 1u)] = x;
    return mwi_sum;
}

static uint32_t locate_r(uint32_t current_index) {
    uint8_t best_k = R_SEARCH_NEAR + 1u;
    uint16_t best = 0;
    for (uint8_t k = R_SEARCH_NEAR + 1u; k <= R_SEARCH_FAR + 1u; k++) {
        uint16_t v = raw_hist[(uint8_t)(pos - k) & (H64 - 1u)];
        if (v > best) {
            best = v;
            best_k = k;
        }
    }
    return current_index - best_k;  // R peak = highest raw sample 20 to 60 samples back
}

static void rate_update(uint32_t r_index, rpeak_beat_t *beat) {
    uint16_t rr_ms = 0;
    uint8_t flags = 0;

    if (have_r) {
        uint32_t gap = r_index - last_r;
        if (gap > (uint32_t)MAX_RR_MS * FS / 1000u) {
            rr_n = 0;
        } else {
            rr_ms = (uint16_t)(gap * 1000u / FS);
        }
    }
    have_r = true;
    last_r = r_index;

    if (rr_ms > 0) {
        if (rr_n >= 2u) {
            uint32_t sum = 0;
            for (uint8_t i = 0; i < rr_n; i++) {
                sum += rr[i];
            }
            int32_t diff = (int32_t)((uint32_t)rr_ms * rr_n) - (int32_t)sum;
            if (diff < 0) {
                diff = -diff;
            }
            if (5ul * (uint32_t)diff > sum) {  // irregular if more than 20% away from the average R-R
                flags |= BEAT_IRREGULAR;
            }
        }
        if (rr_n == RR_AVG) {
            for (uint8_t i = 1; i < RR_AVG; i++) {
                rr[i - 1] = rr[i];
            }
            rr_n--;
        }
        rr[rr_n++] = rr_ms;
    }

    uint16_t bpm_x10 = 0;
    if (rr_n > 0) {
        uint32_t sum = 0;
        for (uint8_t i = 0; i < rr_n; i++) {
            sum += rr[i];
        }
        bpm_x10 = (uint16_t)((600000ul * rr_n + sum / 2u) / sum);  // BPM x 10, from the average of the last (up to) 8 R-R intervals
    }
    if (bpm_x10 > 1000u) {
        flags |= BEAT_TACHY;
    }
    if (bpm_x10 > 0u && bpm_x10 < 600u) {
        flags |= BEAT_BRADY;
    }

    beat->r_index = r_index;
    beat->rr_ms = rr_ms;
    beat->bpm_x10 = bpm_x10;
    beat->flags = flags;
}

bool rpeak_push(uint16_t value, uint32_t index, rpeak_beat_t *beat) {
    if (!have_index || index != last_index + 1u) {
        settle_filters(value);
        restart_rate();
    }
    have_index = true;
    last_index = index;

    uint32_t mwi = filter(value);

    bool is_peak = mwi_prev1 > mwi_prev2 && mwi_prev1 >= mwi;
    int32_t peak = (int32_t)mwi_prev1;
    mwi_prev2 = mwi_prev1;
    mwi_prev1 = mwi;

    if (learn_count < LEARN_LEN) {
        learn_count++;
        if (mwi > learn_max) {
            learn_max = mwi;
        }
        learn_sum += mwi / 256u;
        if (learn_count == LEARN_LEN) {
            if (learn_max < MIN_LEARNED_PEAK) {  // nothing bigger than noise yet, keep learning
                start_learning();
            } else {
                spk = (int32_t)(learn_max / 2u);
                npk = (int32_t)(learn_sum / LEARN_LEN * 128u);
                last_event = index;
            }
        }
        return false;
    }
    if (index - last_event > RELEARN) {  // no beat for 3 s, start learning again
        start_learning();
        restart_rate();
        return false;
    }
    if (!is_peak) {
        return false;
    }

    int32_t threshold = npk + (spk - npk) / 4;  // adaptive threshold
    if (peak <= threshold) {
        npk += (peak - npk) / 8;
        return false;
    }
    uint32_t r = locate_r(index);
    if (have_r && r - last_r <= REFRACTORY) {
        return false;
    }
    if (have_r && r - last_r < T_WAVE && peak < last_qrs_peak / 2) {  // smaller and too early, probably a T wave
        npk += (peak - npk) / 8;
        return false;
    }
    spk += (peak - spk) / 8;
    last_qrs_peak = peak;
    last_event = index;
    rate_update(r, beat);
    return true;
}

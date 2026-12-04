#include "display.h"

#include <stdbool.h>

#include "config.h"
#include "lib/LCD_GFX.h"
#include "lib/ST7735.h"
#include "rpeak.h"

#define C_BG BLACK
#define C_BAR 0x2104u
#define C_LABEL 0x9CD3u
#define C_TEXT WHITE
#define C_TRACE GREEN
#define C_BAD RED
#define C_DIM 0x4208u

#define BAR_H 11u
#define HR_X 2u
#define HR_Y 24u
#define RR_X 82u
#define RR_Y 28u
#define TEMP_X 32u
#define ROW_Y 54u
#define TRACE_TOP 66u
#define TRACE_BOTTOM 127u
#define TRACE_H (TRACE_BOTTOM - TRACE_TOP + 1u)
#define SAMPLES_PER_COL 4u
#define ERASE_AHEAD 6u
#define MIN_SPAN 40u

#define COLQ 8u
static uint16_t colq_lo[COLQ], colq_hi[COLQ];
static uint8_t colq_head, colq_tail;
static uint16_t acc_lo, acc_hi;
static uint8_t acc_n;
static uint16_t sweep_lo = 0xFFFFu, sweep_hi;
static uint16_t scale_lo = 0, scale_hi = 1023;
static uint8_t pen_x;
static uint8_t prev_y;

#define DIRTY_HR (1u << 0)
#define DIRTY_RR (1u << 1)
#define DIRTY_TEMP (1u << 2)
#define DIRTY_STATUS (1u << 3)
static uint8_t dirty;
static uint16_t shown_bpm_x10, shown_rr;
static uint8_t shown_flags;
static int16_t temp_centi;

static void format_digits(char *buf, uint8_t width, uint16_t v) {
    for (uint8_t i = 0; i < width; i++) {
        buf[i] = ' ';
    }
    buf[width] = '\0';
    int8_t i = (int8_t)(width - 1);
    do {
        buf[i--] = (char)('0' + v % 10u);
        v /= 10u;
    } while (v > 0 && i >= 0);
}

static void format_right(char *buf, uint8_t width, uint16_t v) {
    format_digits(buf, width, v);
    if (v == 0) {
        buf[width - 1] = '-';
        buf[width - 2] = '-';
    }
}

static uint8_t y_of(uint16_t v) {
    if (v <= scale_lo) {
        return TRACE_BOTTOM;
    }
    if (v >= scale_hi) {
        return TRACE_TOP;
    }
    return (uint8_t)(TRACE_BOTTOM - (uint32_t)(v - scale_lo) * (TRACE_H - 1u) / (scale_hi - scale_lo));
}

void display_init(void) {
    LCD_setScreen(C_BG);
    LCD_drawBlock(0, 0, LCD_WIDTH - 1, BAR_H - 1, C_BAR);
    char ver[] = "EVE 0.0";
    ver[4] = (char)('0' + EVE_FW_MAJOR);
    ver[6] = (char)('0' + EVE_FW_MINOR);
    LCD_drawString(2, 2, ver, C_TEXT, C_BAR);

    LCD_drawString(HR_X, 14, "HR", C_LABEL, C_BG);
    LCD_drawString(HR_X + 56, 40, "BPM", C_LABEL, C_BG);
    LCD_drawString(RR_X, 14, "RR", C_LABEL, C_BG);
    LCD_drawString(RR_X + 50, 36, "ms", C_LABEL, C_BG);
    LCD_drawString(2, ROW_Y, "TEMP", C_LABEL, C_BG);
    LCD_drawChar(TEMP_X + 31, ROW_Y, 0x7F, C_LABEL, C_BG);
    LCD_drawChar(TEMP_X + 37, ROW_Y, 'C', C_LABEL, C_BG);
    char rate[8];
    format_digits(rate, 3, EVE_SAMPLE_RATE_HZ);
    LCD_drawString(118, ROW_Y, rate, C_LABEL, C_BG);
    LCD_drawString(136, ROW_Y, "S/s", C_LABEL, C_BG);
    LCD_drawBlock(0, TRACE_TOP - 2u, LCD_WIDTH - 1, TRACE_TOP - 2u, C_DIM);

    prev_y = (TRACE_TOP + TRACE_BOTTOM) / 2u;
    dirty = DIRTY_HR | DIRTY_RR | DIRTY_TEMP | DIRTY_STATUS;
}

void display_push_sample(uint16_t value) {
    if (acc_n == 0 || value < acc_lo) {
        acc_lo = value;
    }
    if (acc_n == 0 || value > acc_hi) {
        acc_hi = value;
    }
    if (value < sweep_lo) {
        sweep_lo = value;
    }
    if (value > sweep_hi) {
        sweep_hi = value;
    }
    if (++acc_n < SAMPLES_PER_COL) {
        return;
    }
    acc_n = 0;
    colq_lo[colq_head & (COLQ - 1u)] = acc_lo;  // a new column every 16 ms, drawing it only takes about 0.4 ms
    colq_hi[colq_head & (COLQ - 1u)] = acc_hi;
    colq_head++;
}

void display_set_beat(uint16_t bpm_x10, uint16_t rr_ms, uint8_t flags) {
    if (bpm_x10 != shown_bpm_x10) {
        shown_bpm_x10 = bpm_x10;
        dirty |= DIRTY_HR;
    }
    if (rr_ms != shown_rr) {
        shown_rr = rr_ms;
        dirty |= DIRTY_RR;
    }
    if (flags != shown_flags) {
        shown_flags = flags;
        dirty |= DIRTY_STATUS;
    }
}

void display_set_temp(int16_t centi_c) {
    if (centi_c != temp_centi) {
        temp_centi = centi_c;
        dirty |= DIRTY_TEMP;
    }
}

static void draw_column(uint16_t lo, uint16_t hi) {
    if (pen_x == 0) {
        if (sweep_hi > sweep_lo) {
            uint16_t span = sweep_hi - sweep_lo;
            if (span < MIN_SPAN) {
                span = MIN_SPAN;
            }
            uint16_t mid = (uint16_t)((sweep_lo + sweep_hi) / 2u);
            uint16_t half = (uint16_t)(span / 2u + span / 8u);  // rescale at the start of each sweep, leave 1/8 margin
            scale_lo = mid > half ? mid - half : 0;
            scale_hi = (uint16_t)(mid + half);
        }
        sweep_lo = 0xFFFFu;
        sweep_hi = 0;
    }
    uint8_t erase_x = (uint8_t)((pen_x + ERASE_AHEAD) % LCD_WIDTH);
    LCD_drawVLine(erase_x, TRACE_TOP, TRACE_BOTTOM, C_BG);

    uint8_t y_top = y_of(hi);
    uint8_t y_bot = y_of(lo);
    if (prev_y < y_top) {
        y_top = prev_y;
    }
    if (prev_y > y_bot) {
        y_bot = prev_y;
    }
    LCD_drawVLine(pen_x, y_top, y_bot, C_TRACE);  // draw from min to max so sharp R peaks don't get lost
    prev_y = (uint8_t)((y_of(hi) + y_of(lo)) / 2u);
    pen_x = (uint8_t)(pen_x + 1u == LCD_WIDTH ? 0u : pen_x + 1u);
}

static void draw_hr(void) {
    char s[4];
    format_right(s, 3, (uint16_t)((shown_bpm_x10 + 5u) / 10u));
    LCD_drawStringScaled(HR_X, HR_Y, s, C_TEXT, C_BG, 3);
}

static void draw_rr(void) {
    char s[5];
    format_right(s, 4, shown_rr);
    LCD_drawStringScaled(RR_X, RR_Y, s, C_TEXT, C_BG, 2);
}

static void draw_temp(void) {
    char s[6];
    int16_t t = temp_centi;
    bool neg = t < 0;
    if (neg) {
        t = (int16_t)-t;
    }
    uint16_t t10 = (uint16_t)((t + 5) / 10);
    format_digits(s, 3, (uint16_t)(t10 / 10u));
    if (neg) {
        s[s[1] == ' ' ? 1 : 0] = '-';
    }
    s[3] = '.';
    s[4] = (char)('0' + t10 % 10u);
    s[5] = '\0';
    LCD_drawString(TEMP_X, ROW_Y, s, C_TEXT, C_BG);
}

static void draw_status(void) {
    const char *rhythm = "     ";
    if (shown_flags & BEAT_TACHY) {
        rhythm = "FAST ";
    } else if (shown_flags & BEAT_BRADY) {
        rhythm = "SLOW ";
    } else if (shown_flags & BEAT_IRREGULAR) {
        rhythm = "IRREG";
    }
    LCD_drawString(124, 2, (char *)rhythm, C_BAD, C_BAR);
}

void display_task(void) {  // only one small drawing job each time it is called
    if (colq_tail != colq_head) {
        uint8_t k = colq_tail & (COLQ - 1u);
        draw_column(colq_lo[k], colq_hi[k]);
        colq_tail++;
        return;
    }
    if (dirty & DIRTY_HR) {
        dirty &= (uint8_t)~DIRTY_HR;
        draw_hr();
    } else if (dirty & DIRTY_RR) {
        dirty &= (uint8_t)~DIRTY_RR;
        draw_rr();
    } else if (dirty & DIRTY_TEMP) {
        dirty &= (uint8_t)~DIRTY_TEMP;
        draw_temp();
    } else if (dirty & DIRTY_STATUS) {
        dirty &= (uint8_t)~DIRTY_STATUS;
        draw_status();
    }
}

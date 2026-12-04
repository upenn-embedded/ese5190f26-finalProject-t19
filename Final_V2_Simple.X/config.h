#ifndef EVE_CONFIG_H
#define EVE_CONFIG_H

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#ifndef EVE_BAUD
#define EVE_BAUD 38400UL
#endif

#define EVE_FW_MAJOR 0
#define EVE_FW_MINOR 5
#define EVE_PROTO_VERSION 4
#define EVE_SAMPLE_RATE_HZ 250u  // 250 samples per second, so one index step is 4 ms
#define EVE_SAMPLES_PER_FRAME 10u

#define EVE_BEEP_MS 50u

#define EVE_NO_BEAT_SAMPLES (3u * EVE_SAMPLE_RATE_HZ)  // no beat for 3 s, the LCD shows "--"

#endif

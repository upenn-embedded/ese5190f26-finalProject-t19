/*
 * EVE test firmware — build-time configuration.
 * Board: ATmega328PB Xplained Mini (16 MHz from mEDBG). Protocol: ../docs/protocol.md
 */
#ifndef EVE_CONFIG_H
#define EVE_CONFIG_H

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

/* UART to the PC (USART0 → mEDBG virtual COM). Must match the web app's baud selector. */
#ifndef EVE_BAUD
#define EVE_BAUD 38400UL
#endif

/* Firmware version, reported in every STATUS frame. */
#define EVE_FW_MAJOR 0
#define EVE_FW_MINOR 3
#define EVE_PROTO_VERSION 3
#define EVE_SAMPLE_RATE_HZ 250u
#define EVE_SAMPLES_PER_FRAME 10u

/* Debug pin toggled on every ADC sample: 125 Hz square wave on the scope = 250 S/s (SRS-01).
   PB5 is also the Xplained Mini's user LED, which will look dimly lit. */
#define EVE_DEBUG_DDR DDRB
#define EVE_DEBUG_PIN PINB
#define EVE_DEBUG_BIT PB5

#endif

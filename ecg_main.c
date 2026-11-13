/* 
 * File:   ecg_main.c
 * Author: Juan Ricardo
 *
 * Created on November 13, 2026, 11:52 AM
 */

#define F_CPU 16000000UL

#include <avr/io.h>
#include <avr/interrupt.h>

#define LED PB2
#define BUTTON PB0

volatile uint8_t phase = 0;
volatile uint8_t mode = 0;
volatile uint16_t lastPress = 0;

void Initialize(void)
{
    cli();

    DDRB |= (1 << LED);
    DDRB &= ~(1 << BUTTON);
    PORTB &= ~(1 << LED);
    PORTB |= (1 << BUTTON);

    TCCR1A = 0;
    TCCR1B = (1 << CS11);
    TCNT1 = 0;
    TIFR1 = (1 << ICF1);
    TIMSK1 |= (1 << ICIE1);

    TCCR4A = 0;
    TCCR4B = (1 << WGM42);
    OCR4A = 62499;
    TCNT4 = 0;
    TIMSK4 |= (1 << OCIE4A);
    TCCR4B |= (1 << CS42);

    TCCR3A = 0;
    TCCR3B = (1 << WGM32);
    OCR3A = 12499;
    TCNT3 = 0;
    TIMSK3 |= (1 << OCIE3A);

    sei();
}

ISR(TIMER1_CAPT_vect)
{
    uint16_t now = ICR1;

    if ((uint16_t)(now - lastPress) < 20000) {
        return;
    }

    lastPress = now;

    if (mode == 0) {
        mode = 1;

        TCCR3B &= ~((1 << CS32) |
                    (1 << CS31) |
                    (1 << CS30));

        PORTB &= ~(1 << LED);
    } else {
        mode = 0;
        TCNT4 = 0;
        TIFR4 = (1 << OCF4A);
    }
}

ISR(TIMER4_COMPA_vect)
{
    if (mode == 0) {
        phase = 0;
        TCNT3 = 0;
        TIFR3 = (1 << OCF3A);

        PORTB |= (1 << LED);
        TCCR3B |= (1 << CS31) | (1 << CS30);
    }
}

ISR(TIMER3_COMPA_vect)
{
    if (mode == 0) {
        phase++;

        switch (phase) {
            case 1:
                PORTB &= ~(1 << LED);
                break;

            case 3:
                PORTB |= (1 << LED);
                break;

            case 4:
                PORTB &= ~(1 << LED);

                TCCR3B &= ~((1 << CS32) |
                            (1 << CS31) |
                            (1 << CS30));
                break;
        }
    }
}

int main(void)
{
    Initialize();

    while (1) {
    }
}
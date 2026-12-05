#include "buzzer.h"
#include <avr/io.h>
#include <stdint.h>

// For a 265.84 Hz tone:
#define TONE1_PER 18808  // For 265.84 Hz
#define TONE2_PER 5866
#define TONE3_PER 3695
#define TONE4_PER 9866

static uint8_t selected_tone = 0;
static int8_t octave = 0;
static uint8_t buzzer_playing = 0;


void buzzer_on(const uint8_t tone)
{
    static const uint16_t base_periods[4] = {TONE1_PER, TONE2_PER, TONE3_PER, TONE4_PER};
    uint16_t period = base_periods[tone];

    selected_tone = tone;
    
    if (octave > 0) {
        for (int i = 0; i < octave; i++) {
            period >>= 1;
        }
    } else if (octave < 0) {
        for (int j = 0; j < (-octave); j++) {
            period <<= 1;
        }
    }

    TCA0.SINGLE.PERBUF = period;
    TCA0.SINGLE.CMP0BUF = period >> 1;  // 50% duty cycle
    buzzer_playing = 1;
}
void buzzer_off(void)
{
    TCA0.SINGLE.CMP0BUF = 0;
    buzzer_playing = 0;
}

void increase_octave(void)
{
    if (octave < 2) {
        octave++;
        if (buzzer_playing) {
            buzzer_on(selected_tone);
        }
    }
}

void decrease_octave(void)
{
    if (octave > -2) {
        octave--;
        if (buzzer_playing) {
            buzzer_on(selected_tone);
        }
    }
}
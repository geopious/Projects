#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdio.h>
#include <stdint.h>
#include "buzzer.h"
#include "display_macros.h"
#include "initialisation.h"
#include "cab202.h"
#include "timer.h"
#include "uart.h"

#define MAX_SEQUENCE_LENGTH 100
#define DISPLAY_BLANK 0x7F
void state_machine(); // Function prototype declaration

int main(void) {
    cli();
    
    // Initialize core peripherals
    pwm_init();  // Initialize PWM first
    adc_init();
    button_init();
    spi_init();
    timer_init();
    uart_init();
    
    // Set up first tone immediately
    buzzer_on(0);  // Start first tone (265.84 Hz)
    
    sei();
    
    // Start main game loop
    state_machine();
    return 0;
}
void pwm_init();
void state_machine();

// Game states
typedef enum {
    GENERATE_SEQUENCE,
    PLAY_SEQUENCE,
    GET_INPUT,
    CHECK_INPUT,
    DISPLAY_SUCCESS,
    DISPLAY_FAILURE,
    DISPLAY_SCORE
} state_t;

// Global variables
uint8_t sequence[MAX_SEQUENCE_LENGTH];
uint8_t current_sequence_length = 1;
uint8_t current_step = 0;
uint8_t user_input[MAX_SEQUENCE_LENGTH];
uint8_t input_count = 0;
uint32_t step_start_time = 0;

// Function to convert score to display segments
void display_score(uint8_t score) {
    static const uint8_t digit_patterns[] = {
        0b01000000,  // 0
        0b01111001,  // 1
        0b00100100,  // 2
        0b00110000,  // 3
        0b00011001,  // 4
        0b00010010,  // 5
        0b00000010,  // 6
        0b01111000,  // 7
        0b00000000,  // 8
        0b00010000   // 9
    };
    
    uint8_t tens = score / 10;
    uint8_t ones = score % 10;
    
    // If score > 99, show last two digits with leading zero
    if (score > 99) {
        tens = (score / 10) % 10;
        ones = score % 10;
    }
    
    // For scores < 10, show space in tens position
    uint8_t left = (score < 10 && score <= 99) ? DISPLAY_BLANK : digit_patterns[tens];
    uint8_t right = digit_patterns[ones];
    
    update_display(left, right);
}
#define DISP_BAR_LEFT (DISP_SEG_E & DISP_SEG_F)
#define DISP_BAR_RIGHT (DISP_SEG_B & DISP_SEG_C)

// Function to enable outputs for a given pattern
void enable_outputs(uint8_t pattern) {
    switch(pattern) {
        case 0:  // S1
            update_display(DISP_BAR_RIGHT, DISP_OFF);
            buzzer_on(0);  // 265.84 Hz
            break;
        case 1:  // S2
            update_display(DISP_OFF, DISP_BAR_LEFT);
            buzzer_on(1);
            break;
        case 2:  // S3
            update_display(DISP_BAR_LEFT, DISP_OFF);
            buzzer_on(2);
            break;
        case 3:  // S4
            update_display(DISP_OFF, DISP_BAR_RIGHT);
            buzzer_on(3);
            break;
    }
}
void disable_outputs(void) {
    update_display(DISP_OFF, DISP_OFF);
    buzzer_off();
}


void init_game(void) {
    current_sequence_length = 1;
    current_step = 0;
    input_count = 0;
    
    // Set initial playback delay
    playback_delay = 250;  // Set to 250ms as specified
    disable_outputs();
}

void state_machine(void) {
    init_game();
    state_t current_state = GENERATE_SEQUENCE;
    uint32_t seed = 0x11447851;
    set_seed(seed);
    
    uint8_t pb_previous_state = 0xFF;
    uint8_t pb_current_state = 0xFF;
    uint8_t pb_change;
    uint8_t pb_pressed;
    uint8_t pb_released;
    uint8_t input;
    uint16_t display_time;
    uint16_t step_time;
    
    while (1) {
        switch(current_state) {
            case GENERATE_SEQUENCE: {
                // Generate next step in sequence
                if (current_sequence_length <= MAX_SEQUENCE_LENGTH) {
                    sequence[current_sequence_length - 1] = rng() & 0x03;
                    current_step = 0;
                    current_state = PLAY_SEQUENCE;
                    step_start_time = elapsed_time;
                }
                break;
            }
                
            case PLAY_SEQUENCE: {
                // Play current sequence
                if (current_step < current_sequence_length) {
                    step_time = elapsed_time - step_start_time;
                    
                    if (step_time < playback_delay / 2) {
                        enable_outputs(sequence[current_step]);
                    } else if (step_time < playback_delay) {
                        disable_outputs();
                    } else {
                        current_step++;
                        step_start_time = elapsed_time;
                    }
                } else {
                    current_step = 0;
                    input_count = 0;
                    current_state = GET_INPUT;
                }
                break;
            }
                
            case GET_INPUT: {
                pb_current_state = pb_debounced_state;
                pb_change = pb_current_state ^ pb_previous_state;
                pb_pressed = pb_change & ~pb_current_state;
                
                if (pb_pressed) {
                    input = 0;
                    
                    // Convert button press to input value
                    switch(pb_pressed) {
                        case PIN6_bm: input = 1; break;
                        case PIN7_bm: input = 3; break;
                        case PIN4_bm: input = 2; break;
                        case PIN5_bm: input = 0; break;
                        
                    }
                    
                    user_input[input_count++] = input;
                    enable_outputs(input);
                    step_start_time = elapsed_time;
                    current_state = CHECK_INPUT;
                }
                
                // Also handle UART input
                if (uart_input <= 3) {
                    user_input[input_count++] = uart_input;
                    enable_outputs(uart_input);
                    step_start_time = elapsed_time;
                    uart_input = 4;
                    current_state = CHECK_INPUT;
                }
                
                pb_previous_state = pb_current_state;
                break;
            }
                
            case CHECK_INPUT: {
                display_time = elapsed_time - step_start_time;
                pb_current_state = pb_debounced_state;
                pb_released = (pb_current_state ^ pb_previous_state) & pb_current_state;
                
                if (display_time >= playback_delay / 2 || pb_released) {
                    disable_outputs();
                    
                    // Check if input matches sequence
                    if (user_input[input_count - 1] != sequence[input_count - 1]) {
                        current_state = DISPLAY_FAILURE;
                        step_start_time = elapsed_time;
                    } else if (input_count == current_sequence_length) {
                        current_state = DISPLAY_SUCCESS;
                        step_start_time = elapsed_time;
                    } else {
                        current_state = GET_INPUT;
                    }
                }
                
                pb_previous_state = pb_current_state;
                break;
            }
                
            case DISPLAY_SUCCESS: {
                if (elapsed_time - step_start_time < playback_delay) {
                    update_display(DISP_ON, DISP_ON);
                } else {
                    current_sequence_length++;
                    current_state = GENERATE_SEQUENCE;
                }
                break;
            }
                
            case DISPLAY_FAILURE: {
                if (elapsed_time - step_start_time < playback_delay) {
                    update_display(DISP_SEG_G, DISP_SEG_G);
                } else {
                    current_state = DISPLAY_SCORE;
                    step_start_time = elapsed_time;
                }
                break;
            }
                
            case DISPLAY_SCORE: {
                if (elapsed_time - step_start_time < playback_delay) {
                    display_score(current_sequence_length - 1);
                } else if (elapsed_time - step_start_time < playback_delay * 2) {
                    disable_outputs();
                } else {
                    current_sequence_length = 1;
                    current_state = GENERATE_SEQUENCE;
                }
                break;
            }
        }
    }
}

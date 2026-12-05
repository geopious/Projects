#include "uart.h"

#include <avr/io.h>
#include <avr/interrupt.h>

#include <stdint.h>
#include <stdio.h>
#include "buzzer.h"
volatile uint8_t uart_input = 4;

ISR(USART0_RXC_vect)
{
  
    // Read received data and clear interrupt flag
    char rx_data = USART0.RXDATAL;

    //modifying uart_input if char 1 to 4 is received
    if (rx_data >= '1' && rx_data <= '4'){
      uart_input = rx_data - 49;
    } else if (rx_data == ','){ //modifying if ',' is received
      increase_octave();
    } else if (rx_data == '.'){ //modifying if '.' is received
      decrease_octave();
    }

}

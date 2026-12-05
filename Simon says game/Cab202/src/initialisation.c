#include "initialisation.h"

#include <avr/io.h>

#include <stdio.h>

void adc_init(void)
{
    ADC0.CTRLA = ADC_ENABLE_bm;                              // Enable ADC0
    ADC0.CTRLB = ADC_PRESC_DIV2_gc;                          // Set prescaler to 2
    ADC0.CTRLC = (4 << ADC_TIMEBASE_gp) | ADC_REFSEL_VDD_gc; // Set reference voltage to VDD
    ADC0.CTRLE = 2;                                         // Sample duration
    ADC0.MUXPOS = ADC_MUXPOS_AIN2_gc;                        // Select ADC channel AIN2 (PA2)
}



int uart_putc(char c, FILE *stream)
{
    while (!(USART0.STATUS & USART_DREIF_bm))
        ; //waiting for TXDATA empty
    USART0.TXDATAL = c;

    return c; 
}

static FILE stdio = FDEV_SETUP_STREAM(uart_putc, NULL, _FDEV_SETUP_WRITE);

void uart_init(void)
{
   

    PORTB.DIRSET = PIN2_bm; //enabling pb2
    PORTB.DIRCLR = PIN3_bm;
    USART0.BAUD = 1389;
    USART0.CTRLB = USART_RXEN_bm | USART_TXEN_bm; //enabling rx and tx
    
    //config of 8N1 
    USART0.CTRLC = USART_CHSIZE_8BIT_gc; //8 data bits size
    USART0.CTRLC |= USART_PMODE_DISABLED_gc; //no parity
    USART0.CTRLC |= USART_SBMODE_1BIT_gc; //1 stop bit

    
    USART0.CTRLA |= USART_RXCIE_bm; //enabling for serial cmd parsing
    

    // Setup the standard output stream
    stdout = &stdio;

}

#include "timer.h"

#include <avr/io.h>
#include <stdint.h>

uint16_t playback_delay = 100;

void update_playback_delay(void)
{
   
   //step 1, starting conversion
   ADC0.COMMAND = ADC_START_IMMEDIATE_gc;

   //step 2a, waiting for conversion
   while(!(ADC0.INTFLAGS & ADC_RESRDY_bm)){

   }
   //step 3 reading the conversion result
   uint32_t adc_result = ADC0.RESULT;

   //calculation for linear interpolation.
   playback_delay = 100 + ((adc_result * 400 )>>8);

   //clearing the appropriate flag in the INTFLAGs register
   ADC0.INTFLAGS |= ADC_RESRDY_bm;

}

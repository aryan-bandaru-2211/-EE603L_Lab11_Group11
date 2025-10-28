

/**
 * main.c
 */
#include <uart_ee627.h>
#include "tm4c123gh6pm.h"


#define SWITCH_MASK 0x11

#define RED_LED (1<<1)
#define BLUE_LED (1<<2)
#define GREEN_LED (1<<3)
#define SW2 (1<<4)
#define SW1 (1<<0)

void portf_init();
void delay_ms(uint32_t ms);

int main(void)
{
    portf_init();
    UART_init();

    while(0 == 0)
    {
        if((GPIO_PORTF_DATA_R & SW1) == 0)
        {
            UART_send(0x55);
            delay_ms(200);
        }
        if((GPIO_PORTF_DATA_R & SW2) == 0)
        {
            UART_send(0xAA);
            delay_ms(200);

        }
    }
	return 0;
}


void portf_init()
{
   SYSCTL_RCGC2_R |= 0x00000020;//Enable GPIO

   GPIO_PORTF_LOCK_R = 0x4C4F434B;
   GPIO_PORTF_CR_R = 0x1F;

   GPIO_PORTF_DEN_R |= 0x1F;
   GPIO_PORTF_DIR_R |= 0x0E;

   GPIO_PORTF_PUR_R = 0x11;

   GPIO_PORTF_DATA_R = 0x00;
}
void delay_ms(uint32_t ms)
{
    int i = 0;
    for(; i < ms; i++)
    {
        // This inner loop is roughly 1ms at 16MHz
        int j = 0;
        for(; j < 3180; j++)
        {
            // Do nothing
        }
    }
}

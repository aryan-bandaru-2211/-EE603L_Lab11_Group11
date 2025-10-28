/*
 * uart.c
 *
 *  Created on: Oct 27, 2025
 *      Author: shenlong
 */


#include <uart_ee627.h>

void UART_init()
{
    //Function to setup the necessary GPIO pins in UART

    SYSCTL_RCGC2_R |= 0x00000021; //Enabling Port A and Port F
    GPIO_PORTA_LOCK_R = 0x4C4F434B;
    SYSCTL_RCGCUART_R |= 0x1; //Enable clock UART0
    SYSCTL_RCGCGPIO_R |= (1<<0); //enable clock to Port A

    GPIO_PORTA_AFSEL_R |= (1<<1)  |(1 <<0); //Setting Port A1 and A0 to alternate functionality to enable UART0

    GPIO_PORTA_PCTL_R |= ((1<<0) | (1<<4)); //Enable UART functionality for A1 and A0
    // Enable Digital functionality for PA0 and PA1
    GPIO_PORTA_DEN_R |= 0x03; // Set bits 0 and 1


    //UART config
    //Assuming system clock is at 16MHz Baud Rate: 9600 Clock Div = 16
    // IBRD = 104
    UART0_CTL_R &= ~(1<<0); //Disable UART0
    UART0_IBRD_R = 104;
    UART0_FBRD_R = 11;
    UART0_LCRH_R |= (0x3 << 5); //Word length to be 8 bits
    UART0_CC_R = 0x5;
    UART0_CTL_R |= (1<<0)|(1<<8)|(1<<9); //Enable UART Transmit and receive



}

void UART_send(char data)
{
    //Function to send data via uart

    //Wait until data is written
    while((UART0_FR_R & (1<<5) != 0))
    {

    }
    //Writing data
    UART0_DR_R  = data;
}

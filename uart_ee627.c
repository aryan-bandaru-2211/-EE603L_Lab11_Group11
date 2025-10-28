/*
 * uart.c
 *
 * Created on: Oct 27, 2025
 * Author: shenlong
 */

#include <uart_ee627.h> // Assuming this contains TM4C register definitions

void UART_init()
{
    // 1. Enable Clock for UART7 and GPIO Port E
    SYSCTL_RCGCUART_R |= (1 << 7);  // Enable clock for UART7
    SYSCTL_RCGCGPIO_R |= (1 << 4);  // Enable clock for Port E


    // 2. Configure GPIO Pins PE0 and PE1 for UART7
    //    PE0 is U7RX, PE1 is U7TX
    GPIO_PORTE_AFSEL_R |= (1 << 0) | (1 << 1); // Enable alternate functionality for PE0 and PE1

    // Set PCTL for PE0 (PMC0) and PE1 (PMC1) to UART function (value = 1)
    GPIO_PORTE_PCTL_R |= (1 << 0) | (1 << 4);

    GPIO_PORTE_DEN_R |= (1 << 0) | (1 << 1);   // Enable digital functionality for PE0 and PE1

    // 3. Configure UART7
    //    Assuming 16MHz system clock and 9600 baud rate
    //    IBRD = 104, FBRD = 11

    UART7_CTL_R &= ~(1 << 0);        // Disable UART7 during configuration
    UART7_IBRD_R = 104;             // Set Integer Baud Rate Divisor
    UART7_FBRD_R = 11;              // Set Fractional Baud Rate Divisor
    UART7_LCRH_R |= (0x3 << 5);     // Set 8-bit word length (WLEN = 0b11)
    UART7_CC_R = 0x5;               // Use PIOSC (16MHz) as the clock source
    UART7_CTL_R |= (1 << 0) | (1 << 8) | (1 << 9); // Enable UART7, TXE (bit 8), and RXE (bit 9)
}

void UART_send(char data)
{
    // Wait until the Transmit FIFO is not full (TXFF bit is 0)
    while((UART7_FR_R & (1 << 5)) != 0)
    {
        // Wait...
    }

    // Write the data to the UART Data Register
    UART7_DR_R = data;
}

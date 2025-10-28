/*
 * uart.h
 *
 *  Created on: Oct 27, 2025
 *      Author: shenlong
 */

#ifndef UART_EE627_H_
#define UART_EE627_H_

#include "tm4c123gh6pm.h"
#include "stdint.h"


void UART_init();

void UART_send(char data);

#endif /* UART_EE627_H_ */

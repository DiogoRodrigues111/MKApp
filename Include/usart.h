/*
 * usart.h
 *
 *  Created on: Jun 12, 2025
 *      Author: Diogo R Roessler
 */

#ifndef INCLUDE_USART_H_
#define INCLUDE_USART_H_

#include <stdint.h>
#include <string>
#include "gpio.h"

class CUsart1 {
public:
	CUsart1();
	CUsart1(uint8_t TxVal);
	~CUsart1();

	void TXSender(uint8_t val);
	uint8_t RXReceiver();
};

#endif // USE_WITHOUT_HAL_ST

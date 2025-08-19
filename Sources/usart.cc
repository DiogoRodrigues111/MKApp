/*
 * usart.cc
 *
 *  Created on: Jun 12, 2025
 *      Author: Diogo R Roessler
 */

#include "usart.h"
#include <iostream>
#include <string>
#include <cstdint>
#include <cstring>
#include "serialize.h"
#include "gpio.h"

uint8_t val = 0;

CUsart1::CUsart1() {}

CUsart1::CUsart1(uint8_t TxVal)
{
	CUSTOM_RCC_APB2ENR |= CUSTOM_RCC_APB2ENR_IOPAEN | CUSTOM_RCC_APB2ENR_USART1EN;

	GPIOA_CRH &= ~CUSTOM_GPIO_CRH_CNF9; // TX
	GPIOA_CRH &= ~CUSTOM_GPIO_CRH_CNF10; // RX

	GPIOA_CRH |= ( CUSTOM_GPIO_CRH_MODE9_0 | CUSTOM_GPIO_CRH_MODE9_1 );
	GPIOA_ODR |= CUSTOM_GPIO_CRH_CNF9; // TX output

	GPIOA_CRH |= ( CUSTOM_GPIO_CRH_MODE10_0 | CUSTOM_GPIO_CRH_MODE10_1 );
	GPIOA_IDR |= CUSTOM_GPIO_CRH_CNF10; // RX floating input - CHECK IT ([8U]) is right

	USART1_BRR = 0x271;

	val = TxVal;
}

CUsart1::~CUsart1()
{
	val = 0;
}

void CUsart1::TXSender(uint8_t val)
{
	while ( !(USART1_SR & USART_TXE_EN) );
	USART1_DR = val;
}

uint8_t CUsart1::RXReceiver()
{
	while ( !(USART1_SR & USART_RXNE_EN) );
	return USART1_DR;
}

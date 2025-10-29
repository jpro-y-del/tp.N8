#ifndef USART_H
#include USART_H
#include "stm32f103xb.h"
void usart_init(USART_TypeDef*, int baudrate);
void usart_send_char(USART_TypeDef*, char);
void usart_send_string(USART_TypeDef*, char*);
char usart_recibir_char(USART_TypeDef*);
#endif
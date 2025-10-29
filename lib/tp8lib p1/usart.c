#include "usart.h"
#include "stm32f103xb.h"

#define TX1 9
#define RX1 10

#define TX2 2
#define RX2 3

#define TX3 10
#define RX3 11

void  usart_init(USART_TypeDef* usartx, int baudrate){
    int valor;
    if(usartx==USART1){
        RCC->APB2ENR |= RCC_APB2ENR_IOPAEN|RCC_APB2ENR_USART1EN;

        GPIOA->CRH & =~(0Xf << (TX1%8)*4);
        GPIOA->CRH & =~(0Xf << (RX1%8)*4);
        GPIOA->CRH & =~(0xb << (TX1%8)*4);
        GPIOA->CRH & =~(0X4 << (RX1%8)*4);

       float USART1 -> BRR |= (72000000/(16*baudrate));
       
    }
    if(usartx==USART2){
        RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
        RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;

        GPIOA->CRL & =~(0Xf << TX2*4);
        GPIOA->CRL & =~(0Xf << RX2*4);
        GPIOA->CRL & =~(0xb << TX2*4);
        GPIOA->CRL & =~(0X4 << RX2*4);

        USART2 -> BRR |= ((16*baudrate)/36000000);

    }
    if(usartx==USART3){
        RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
        RCC->APB1ENR |= RCC_APB1ENR_USART3EN;

        GPIOA->CRH & =~(0Xf << (TX3%8)*4);
        GPIOA->CRH & =~(0Xf << (RX3%8)*4);
        GPIOA->CRH & =~(0xb << (TX3%8)*4);
        GPIOA->CRH & =~(0X4 << (RX3%8)*4);

        USART3 -> BRR |= ((16*baudrate)/36000000);
    }
    usartx-> CR1 |= USART_CR1_TE |= USART_CR1_RE |= USART_CR1_UE ;
}
void usart_send_char(USART_TypeDef* usartx, char carac){
    while(!(usartx->SR & USART_SR_TXE)){
    usartx -> DR = carac;
    }
}
void usart_send_string(USART_TypeDef* usartx, char dato){
    while(!(usartx->SR & USART_SR_TXE)){
    usartx -> DR = dato;
    }
}
char usart_recibir_char(USART_TypeDef* usartx){
    while(!(usartx->SR & USART_SR_RXNE)){
    char recb = usartx->DR;
    }
}
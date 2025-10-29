#include "spi.h"

#define SSa 4
#define SCKa 5
#define MISOa 6
#define MOSIa 7

#define SSb 12
#define SCKb 13
#define MISOb 14
#define MOSIb 15

void spi_init(SPI_TypeDef* spix){

    spix->CR1 |= SPI_CR1_MSTR;
    spix->CR1 |= SPI_CR1_SSM; 
    spix->CR1 |= SPI_CR1_SSI; 
    spix->CR1 |= SPI_CR1_BR_0;
    spix->CR1 &= ~SPI_CR1_CPOL;
    spix->CR1 &= ~SPI_CR1_CPHA;
    spix->CR1 |= SPI_CR1_SPE; 

    if(spix == SPI1){
        RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
        RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
        RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;
       
        
        GPIOA->CRL &= ~(0xF << SSa*4);
        GPIOA->CRL &= ~(0xF << SCKa*4);
        GPIOA->CRL &= ~(0xF << MISOa*4);
        GPIOA->CRL &= ~(0xF << MOSIa*4);

        GPIOA->CRL |= (0x3 << SSa*4);
        GPIOA->CRL |= (0xb << SCKa*4);
        GPIOA->CRL |= (0x4 << MISOa*4); 
        GPIOA->CRL |= (0xb << MOSIa*4);

    }else if(spix == SPI2){
        RCC->APB1ENR |= RCC_APB1ENR_SPI2EN;
        RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
        RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;


        GPIOB->CRH &= ~(0xF << (SSb%8)*4);
        GPIOB->CRH &= ~(0xF << (SCKb%8)*4);
        GPIOB->CRH &= ~(0xF << (MISOb%8)*4);
        GPIOB->CRH &= ~(0xF << (MOSIb%8)*4);

        GPIOB->CRH |= (0x3 << (SSb%8)*4);
        GPIOB->CRH |= (0xb << (SCKb%8)*4);
        GPIOB->CRH |= (0x4 << (MISOb%8)*4);
        GPIOB->CRH |= (0xb << (MOSIb%8)*4);
    }   
}
void spi_ss(SPI_TypeDef* spix){ 
    if(spix == SPI1){
        GPIOA->BSRR |= (1 << SSa); 
    }else if(spix == SPI2){
        GPIOB->BSRR |= (1 << SSb); 
    }
}
void spi_nss(SPI_TypeDef* spix){ 
    if(spix == SPI1){
        GPIOA->BRR |= (1 << SSa); 
    }else if(spix == SPI2){
        GPIOB->BRR |= (1 << SSb); 
    }
}
char spi_rw_byte(SPI_TypeDef* spix, char data){
    while(! SPI_SR_TXE); 
    spix->DR = data; 
    while(! SPI_SR_RXNE); 
    return spix->DR;
}
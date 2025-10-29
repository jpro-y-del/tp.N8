#include "i2c.h"
#include "stm32f103xb.h"

#define Tx1 6
#define Rx1 7
#define Tx2 10
#define Rx2 11

void i2c_init(I2C_TypeDef* i2cx){
    I2C-> CR1|= I2C_CR1_PE;
    I2C-> CR1|= I2C_CR1_SWRST;

  if (i2cx == I2C1){
    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;

    GPIOB->CRL & =~(0Xf << Tx1*4);
    GPIOB->CRL & =~(0Xf << Rx1*4);
    GPIOB->CRL |= (0xE << Tx1*4);
    GPIOB->CRL |= (0xE << Rx1*4);
  }
  if (i2cx == I2C2){
    RCC->APB1ENR |= RCC_APB1ENR_I2C2EN;
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;

    GPIOB->CRH & =~(0Xf << (Tx2%8)*4);
    GPIOB->CRH & =~(0Xf << (Rx2%8)*4);
    GPIOB->CRH |= (0xE << (Tx2%8)*4);
    GPIOB->CRH |= (0xE << (Rx2%8)*4);
    
  }
}
void i2c_start(I2C_TypeDef* sta){
    while(! I2C_SR1_SB);
    sta->CR1 |= I2C_CR1_START;
}

void i2c_stop(I2C_TypeDef* sto){
    while(! I2C_SR1_STOPF);
    sto->CR1 |= I2C_CR1_STOP;
}

void i2c_send_direccion(I2C_TypeDef* i2cx, char direcc){
    while(! I2C_SR1_ADDR);
    i2cx->DR = direcc;
}

void i2c_send_byte(I2C_TypeDef* i2cx, char biite){
    while(! I2C_SR1_TXE);// espero aca hasta que txe = 1 para poder enviar el bite
    i2cx->DR = biite;
}

char i2c_recibir_byte_ack(I2C_TypeDef* i2cx){
    while(! I2C_SR1_RXNE);
    i2cx->CR1 |= I2C_CR1_ACK;
    return i2cx->DR;
}

char i2c_recibir_byte_nack(I2C_TypeDef* i2cx){
    while(! I2C_SR1_RXNE);
    i2cx->CR1 &= ~I2C_CR1_ACK;
    return i2cx->DR;
}

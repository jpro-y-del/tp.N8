#ifndef I2C_H
#include I2C_H
#include "stm32f103xb.h"
    void i2c_init(I2C_TypeDef*i2cx);
    void i2c_start(I2C_TypeDef*sta);
    void i2c_stop(I2C_TypeDef*sto);
    void i2c_send_direccion(I2C_TypeDef*i2cx, char direcc);
    void i2c_send_byte(I2C_TypeDef*i2cx,char biite);
    char i2c_recibir_byte_ack(I2C_TypeDef*i2cx);
    char i2c_recibir_byte_nack(I2C_TypeDef*i2cx );
#endif
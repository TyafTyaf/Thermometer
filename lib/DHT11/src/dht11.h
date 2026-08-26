#pragma once
#include "stm32f1xx_hal.h"

typedef struct {
    GPIO_TypeDef* port;      // Указатель на порт (GPIOA, GPIOB, etc.)
    TIM_HandleTypeDef* tim;      // Указатель на порт (GPIOA, GPIOB, etc.)

    uint16_t pin;            // Номер пина (GPIO_PIN_0, GPIO_PIN_1, etc.)
    uint16_t timeout_cfg;    // Таймаут
} DHT_HandleTypeDef;

uint8_t catch_signal(DHT_HandleTypeDef *hdht,GPIO_PinState pinstate);
uint8_t DHT_ping(DHT_HandleTypeDef *hdht);
uint8_t DHT11_readdata(DHT_HandleTypeDef *hdht, uint8_t* hum, float* temp);
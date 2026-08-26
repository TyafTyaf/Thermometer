#include "stm32f1xx_hal.h"
#include "dht11.h"

uint8_t catch_signal(DHT_HandleTypeDef *hdht, GPIO_PinState pinstate){
  uint16_t current_value = __HAL_TIM_GetCounter(hdht->tim);
  uint16_t timeout_cfg = hdht->timeout_ms;
  uint32_t start_tick = HAL_GetTick();  // Текущее время в мс

  while(HAL_GPIO_ReadPin(hdht->port, hdht->pin) == pinstate){
    if(HAL_GetTick() - start_tick > timeout_cfg)
      return 0;
  }

  return (__HAL_TIM_GetCounter(hdht->tim) - current_value);
}

static uint8_t DHT11_INIT(DHT_HandleTypeDef *hdht){
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  GPIO_InitStruct.Pin = hdht->pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(hdht->port, &GPIO_InitStruct);

  HAL_GPIO_WritePin(hdht->port, hdht->pin, GPIO_PIN_RESET);
  HAL_Delay(18);
  HAL_GPIO_WritePin(hdht->port, hdht->pin, GPIO_PIN_SET);

  GPIO_InitStruct.Pin = hdht->pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(hdht->port, &GPIO_InitStruct);

  if (!catch_signal(hdht,GPIO_PIN_SET))
    return 0;

  if (!catch_signal(hdht,GPIO_PIN_RESET))
    return 0;

  if (!catch_signal(hdht,GPIO_PIN_SET))
    return 0;

  return 1;
}

uint8_t DHT11_ping(DHT_HandleTypeDef *hdht){
  uint8_t response = DHT11_INIT(hdht);
  return response;
}

uint8_t DHT11_readdata(DHT_HandleTypeDef *hdht, uint8_t* hum, float* temp){
  uint8_t response = DHT11_INIT(hdht);
  if(!response)
    return 0;
  uint8_t bytes[5] = {};
  for (int i = 0;i<5;i++){
    uint8_t bit = 0;
    for(int j = 0;j<8;j++){
      uint8_t delay = catch_signal(hdht,GPIO_PIN_RESET);
      uint8_t delay2 = catch_signal(hdht,GPIO_PIN_SET);
      bit |= (delay2>50?1:0) << (7 - j);
    }
    bytes[i] = bit;
  }

  *hum = bytes[0];
  *temp = bytes[2] + bytes[3] / 10.0f;

  return 1;
}
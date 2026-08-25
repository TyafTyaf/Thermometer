#include "stm32f1xx_hal.h"
#include "dht11.h"

static get_high(){

}

static get_low(){

}

static uint8_t DHT11_INIT(DHT_HandleTypeDef *hdht){
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  uint16_t timeout = 0;
  uint16_t timeout_cfg = hdht->timeout_cfg;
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

  timeout = 0;
  while(HAL_GPIO_ReadPin(hdht->port, hdht->pin) == GPIO_PIN_SET){
    timeout++; 
    if(timeout > timeout_cfg){
      return 0; // Датчик не отвечает или отключен
    }
  }

  // Ожидание HIGH
  timeout = 0;
  while(HAL_GPIO_ReadPin(hdht->port, hdht->pin) == GPIO_PIN_RESET){
    timeout++; 
    if(timeout > timeout_cfg){
      return 0;
    }
  }

  // Ожидание LOW (конец стартового импульса)
  timeout = 0;
  while(HAL_GPIO_ReadPin(hdht->port, hdht->pin) == GPIO_PIN_SET){
    timeout++; 
    if(timeout > timeout_cfg){
      return 0;
    }
  }

  return 1;
}

uint8_t DHT_ping(DHT_HandleTypeDef *hdht){
    uint8_t response = DHT11_INIT(hdht);
    return response;
}
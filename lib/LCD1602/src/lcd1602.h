#pragma once
#include "stm32f1xx_hal.h"

typedef struct {
    I2C_HandleTypeDef *hi2c;
    uint8_t address; 
    uint8_t backlight;   
    uint8_t cursor;   
    uint8_t blink_cursor;   
} LCD_HandleTypeDef;

void LCD_Init(LCD_HandleTypeDef *hlcd,I2C_HandleTypeDef *hi2c);
void WritePulse(I2C_HandleTypeDef *hi2c,uint8_t value);
void WriteChar(LCD_HandleTypeDef *hlcd,uint8_t value);
void SetCursor(LCD_HandleTypeDef *hlcd,uint8_t row,uint8_t column);
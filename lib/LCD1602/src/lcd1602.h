#pragma once
#include "stm32f1xx_hal.h"

typedef struct {
    I2C_HandleTypeDef *hi2c;
    uint8_t address; 
    uint8_t backlight;
} LCD_HandleTypeDef;

void LCD1602_LCD_Init(LCD_HandleTypeDef *hlcd, I2C_HandleTypeDef *hi2c, uint8_t address, uint8_t backlight);
void LCD1602_DisplayOnOff(LCD_HandleTypeDef *hlcd, uint8_t D, uint8_t C, uint8_t B);
void LCD1602_WriteChar(LCD_HandleTypeDef *hlcd,uint8_t value);
void LCD1602_SetCursor(LCD_HandleTypeDef *hlcd,uint8_t row,uint8_t column);
void LCD1602_ClearDisplay(LCD_HandleTypeDef *hlcd);
void LCD1602_WriteString(LCD_HandleTypeDef *hlcd, const char *str);
void LCD1602_WriteInt(LCD_HandleTypeDef *hlcd, int32_t n);

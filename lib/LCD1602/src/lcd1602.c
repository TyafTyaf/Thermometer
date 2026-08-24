#include "stm32f1xx_hal.h"
#include "lcd1602.h"

#define Light 0x08
#define Enable 0x04
#define Read 0x02 
#define Data 0x01

void WritePulse(I2C_HandleTypeDef *hi2c,uint8_t value){
    uint8_t byte; 
    byte = value & ~Enable;  
    HAL_I2C_Master_Transmit(hi2c, 0x27 << 1, &byte, 1, 100);

    HAL_Delay(1);

    byte = value | Enable;
    HAL_I2C_Master_Transmit(hi2c, 0x27 << 1, &byte, 1, 100);
    
    HAL_Delay(1);
    
    byte = value & ~Enable;  
    HAL_I2C_Master_Transmit(hi2c, 0x27 << 1, &byte, 1, 100);
}

void LCD_Init(LCD_HandleTypeDef *hlcd, I2C_HandleTypeDef *hi2c){
    hlcd->hi2c = hi2c;
    const uint8_t cmd[] = {
        0x30,0x30,0x30,
        0x20,
        0x20,0xC0,
        0X00,0X80,
        0X00,0X10,
        0X00,0X60
    };
    for(int i = 0; i < 12; i++){
        WritePulse(hlcd->hi2c, cmd[i]);
    }
}

void WriteChar(LCD_HandleTypeDef *hlcd,uint8_t value){
    WritePulse(hlcd->hi2c,Data | Light | (value & 0xF0));
    WritePulse(hlcd->hi2c,Data | Light| (value << 4));
}

void SetCursor(LCD_HandleTypeDef *hlcd,uint8_t row,uint8_t column){
    WritePulse(hlcd->hi2c,(row == 0)?0x40:0xC0 | Light);
    WritePulse(hlcd->hi2c,column << 4 | Light);
}
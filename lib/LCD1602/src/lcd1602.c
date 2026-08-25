#include "stm32f1xx_hal.h"
#include "lcd1602.h"

#define Light 0x08
#define Enable 0x04
#define Read 0x02 
#define Data 0x01

static void LCD1602_WritePulse(LCD_HandleTypeDef *hlcd,uint8_t value){
    uint8_t byte; 
    byte = value & ~Enable;  
    HAL_I2C_Master_Transmit(hlcd->hi2c, hlcd->address, &byte, 1, 100);

    HAL_Delay(1);

    byte = value | Enable;
    HAL_I2C_Master_Transmit(hlcd->hi2c, hlcd->address, &byte, 1, 100);
    
    HAL_Delay(1);
    
    byte = value & ~Enable;  
    HAL_I2C_Master_Transmit(hlcd->hi2c, hlcd->address, &byte, 1, 100);
}

static void LCD1602_WriteCmd(LCD_HandleTypeDef *hlcd,uint8_t value){
    LCD1602_WritePulse(hlcd,hlcd->backlight | (value & 0xF0));
    LCD1602_WritePulse(hlcd,hlcd->backlight | (value << 4));
}

void LCD1602_LCD_Init(LCD_HandleTypeDef *hlcd, I2C_HandleTypeDef *hi2c, uint8_t address, uint8_t backlight){
    hlcd->hi2c = hi2c;
    hlcd->address = address << 1;
    hlcd->backlight = 0;
    if (backlight)
        hlcd->backlight = 0x08;
    const uint8_t cmd[] = {
        0x30,0x30,0x30,
        0x20,
        0x20,0xC0,
        0X00,0X80,
        0X00,0X10,
        0X00,0X60
    };
    for(int i = 0; i < 12; i++){
        LCD1602_WritePulse(hlcd, cmd[i]);
    }
}

void LCD1602_DisplayOnOff(LCD_HandleTypeDef *hlcd, uint8_t D, uint8_t C, uint8_t B){
    LCD1602_WriteCmd(hlcd,0x8 | D << 2 | C << 1 | B);
}

void LCD1602_WriteChar(LCD_HandleTypeDef *hlcd,uint8_t value){
    LCD1602_WritePulse(hlcd,Data | Light | (value & 0xF0));
    LCD1602_WritePulse(hlcd,Data | Light | (value << 4));
}

void LCD1602_SetCursor(LCD_HandleTypeDef *hlcd,uint8_t row,uint8_t column){
    LCD1602_WriteCmd(hlcd,column | ((row == 0)?0x00:0x40) | 0x80);
}

void LCD1602_ClearDisplay(LCD_HandleTypeDef *hlcd){
    LCD1602_WriteCmd(hlcd,1);
}

void LCD1602_WriteString(LCD_HandleTypeDef *hlcd,const char *str){
    while (*str != '\0') {
        LCD1602_WriteChar(hlcd, *str++);
    }
}

void LCD1602_WriteInt(LCD_HandleTypeDef *hlcd, int32_t n){
    if (n==0){
        LCD1602_WriteChar(hlcd,'0');
        return;
    }
    uint8_t buf[10];
    uint8_t l = 0;
    if(n < 0){
        LCD1602_WriteChar(hlcd,'-');
        n = n * -1;
    }
    while (n != 0){
        buf[l++] = n % 10;
        n = n / 10;
    }
    for(int i = l-1; i > -1; i--){
        LCD1602_WriteChar(hlcd,buf[i] + '0');
    }
}

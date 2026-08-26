# Библиотека LCD1602 I2C для STM32F1

## Обзор
Данная библиотека предназначена для управления **LCD дисплеем 1602** через **I2C** с использованием **HAL-библиотеки STM32F1**. Она предоставляет простой интерфейс для вывода текста, чисел, управления курсором и настройки отображения.

## Возможности
- Работа через I2C (расширитель PCF8574)
- Управление подсветкой
- Включение/выключение дисплея, курсора и мигания
- Вывод строк и целых чисел
- Установка позиции курсора (строка/столбец)
- Очистка дисплея

---

## Основные функции

### `LCD1602_LCD_Init`
```c
void LCD1602_LCD_Init(LCD_HandleTypeDef *hlcd, I2C_HandleTypeDef *hi2c, uint8_t address, uint8_t backlight);
```
Инициализирует LCD дисплей.  
- `address` – I2C адрес расширителя (например, `0x27`)  
- `backlight` – `1` включить подсветку, `0` выключить

---

### `LCD1602_DisplayOnOff`
```c
void LCD1602_DisplayOnOff(LCD_HandleTypeDef *hlcd, uint8_t D, uint8_t C, uint8_t B);
```
Управляет отображением, курсором и миганием.  
- `D` – дисплей включён (`1`) / выключён (`0`)  
- `C` – курсор видим (`1`) / скрыт (`0`)  
- `B` – мигание курсора (`1`) / без мигания (`0`)

Пример:  
`LCD1602_DisplayOnOff(&lcd, 1, 1, 0);` — дисплей включён, курсор видим, без мигания.

---

### `LCD1602_WriteChar`
```c
void LCD1602_WriteChar(LCD_HandleTypeDef *hlcd, uint8_t value);
```
Выводит один символ в текущую позицию курсора.

---

### `LCD1602_SetCursor`
```c
void LCD1602_SetCursor(LCD_HandleTypeDef *hlcd, uint8_t row, uint8_t column);
```
Устанавливает курсор в заданную позицию.  
- `row` – 0 (верхняя) или 1 (нижняя)  
- `column` – от 0 до 15

---

### `LCD1602_ClearDisplay`
```c
void LCD1602_ClearDisplay(LCD_HandleTypeDef *hlcd);
```
Очищает экран и возвращает курсор в начальную позицию.

---

### `LCD1602_WriteString`
```c
void LCD1602_WriteString(LCD_HandleTypeDef *hlcd, const char *str);
```
Выводит строку текста на дисплей.

---

### `LCD1602_WriteInt`
```c
void LCD1602_WriteInt(LCD_HandleTypeDef *hlcd, int32_t n);
```
Выводит целое число (поддерживает отрицательные значения).

---

## Пример использования
```c
LCD_HandleTypeDef lcd;

// Инициализация (адрес 0x27, подсветка включена)
LCD1602_LCD_Init(&lcd, &hi2c1, 0x27, 1);

// Очистка и вывод текста
LCD1602_ClearDisplay(&lcd);
LCD1602_SetCursor(&lcd, 0, 0);
LCD1602_WriteString(&lcd, "Hello, STM32!");

LCD1602_SetCursor(&lcd, 1, 0);
LCD1602_WriteString(&lcd, "Value: ");
LCD1602_WriteInt(&lcd, -123);
```
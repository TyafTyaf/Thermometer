# README.md

# DHT11 Library for STM32F1xx

Библиотека для работы с датчиком температуры и влажности DHT11 на микроконтроллерах STM32F1xx.

## 📦 Структура библиотеки

```
dht11.h      - Заголовочный файл с API
dht11.c      - Реализация функций
```

## 🔌 Подключение датчика

```
STM32          DHT11
------         -----
  VCC (3.3V)   → VCC
  GND          → GND
  GPIO_PIN     → DATA (с резистором 4.7кОм к VCC)
```

## ⚙️ Настройка таймера

Для работы библиотеки требуется таймер с частотой **1 МГц** (1 тик = 1 мкс).

### 1. Настройка в CubeMX

1. Включите таймер (TIM2, TIM3, TIM4 или TIM5)
2. Настройте параметры:
   - **Prescaler**: `(SystemClock / 1000000) - 1`
   - **Counter Mode**: Up
   - **Period**: `0xFFFF`
   - **Clock Division**: No Division

### 2. Пример для System Clock = 72 МГц

```c
void MX_TIM2_Init(void) {
    htim2.Instance = TIM2;
    htim2.Init.Prescaler = 71;          // 72 МГц / 72 = 1 МГц
    htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim2.Init.Period = 0xFFFF;         // 16-битный таймер
    htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    HAL_TIM_Base_Init(&htim2);
}
```

### 3. Запуск таймера

```c
// Обязательно запустите таймер перед использованием
HAL_TIM_Base_Start(&htim2);
```

## 📝 Настройка пина в CubeMX

### 1. Настройка GPIO

1. Выберите пил для подключения DHT11
2. Настройте режим: **Output Open-Drain**
3. Включите Pull-up
4. Скорость: **Low**

### 2. Пример для GPIOB, PIN0

```c
__HAL_RCC_GPIOB_CLK_ENABLE();

GPIO_InitTypeDef GPIO_InitStruct = {0};
GPIO_InitStruct.Pin = GPIO_PIN_0;
GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
GPIO_InitStruct.Pull = GPIO_PULLUP;
GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
```

## 💻 Использование библиотеки

### 1. Инициализация структуры

```c
DHT_HandleTypeDef hdht;

// Заполните структуру
hdht.port = GPIOB;           // Порт
hdht.pin = GPIO_PIN_0;       // Пин
hdht.tim = &htim2;           // Таймер
hdht.timeout_ms = 5;         // Таймаут (мс)
```

### 2. Функции API

| Функция | Описание | Возвращает |
|---------|----------|------------|
| `DHT11_ping()` | Проверка наличия датчика | 1 - найден, 0 - не найден |
| `DHT11_readdata()` | Чтение температуры и влажности | 1 - успех, 0 - ошибка |

### 3. Полный пример

```c
#include "stm32f1xx_hal.h"
#include "dht11.h"

DHT_HandleTypeDef hdht;

int main(void) {
    HAL_Init();
    SystemClock_Config();
    
    // Настройка таймера (см. выше)
    MX_TIM2_Init();
    HAL_TIM_Base_Start(&htim2);
    
    // Инициализация DHT
    hdht.port = GPIOB;
    hdht.pin = GPIO_PIN_0;
    hdht.tim = &htim2;
    hdht.timeout_ms = 5;
    
    uint8_t humidity;
    float temperature;
    
    while (1) {
        if (DHT11_readdata(&hdht, &humidity, &temperature)) {
            // Успешное чтение
            printf("Humidity: %d%%\r\n", humidity);
            printf("Temperature: %.1f°C\r\n", temperature);
        } else {
            // Ошибка чтения
            printf("DHT11 read error!\r\n");
        }
        
        HAL_Delay(2000);  // Пауза 2 секунды
    }
}
```

## ⚠️ Важные моменты

### Требования к таймеру
- ✅ Частота: **точно 1 МГц**
- ✅ Таймер должен быть **запущен** (`HAL_TIM_Base_Start()`)
- ✅ Таймер должен быть **16-битным** (TIM2-TIM5)

### Требования к пину
- ✅ Режим: **Output Open-Drain**
- ✅ Подтяжка: **Pull-up** (внешний резистор 4.7кОм обязателен!)
- ✅ Скорость: **Low**

### Ограничения DHT11
- ⏱️ Минимальная пауза между чтениями: **2 секунды**
- 🌡️ Диапазон: 0-50°C, ±2°C
- 💧 Влажность: 20-90%, ±5%

## 🐛 Решение проблем

| Проблема | Решение |
|----------|---------|
| Не отвечает | Проверьте питание (3.3-5V) и подтяжку (4.7кОм) |
| Таймаут | Проверьте частоту таймера (1 МГц) |
| Ошибка данных | Увеличьте паузу между чтениями |
| Зависает | Убедитесь, что таймер запущен |


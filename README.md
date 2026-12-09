# 🔐 miniproject_safe

[🇺🇦 Українська](#-українська) | [en English](#-english)

---

![Scheme](safe.png)

## 🇺🇦 Українська

Електронний кодовий замок (сейф) на базі мікроконтролера **Adafruit Metro ESP32-S3** з використанням фреймворку **ESP-IDF** та середовища **PlatformIO**.

### ✨ Основний функціонал

* **Динамічне задання пароля:** при першому запуску система очікує введення нового 4-значного коду і зберігає його як актуальний пароль.
* **Апаратний підрахунок імпульсів (PCNT):** точне зчитування обертів енкодера без втрати кроків (`encoder.c`).
* **Захист від брязкоту контактів (Debounce):** програмна фільтрація переривань кнопок через високоточний таймер `esp_timer_get_time()` (поріг `200 мс`).
* **Система обмеження спроб:** користувач має **3 спроби** (`tries = 3`) для введення правильного коду. Після вичерпання спроб замок переходить у режим тривожного блокування (`block()`), що потребує апаратного перезавантаження пристрою.
* **Звукова та механічна індикація:**
  * Сервопривід відкриває та закриває засув (`servo_open()`, `servo_close()`).
  * Пасивний бузер відтворює мелодії успіху, помилки та тривоги через `LEDC` PWM (`pitches.h`).

### ⚙️ Логіка роботи

1. **Ініціалізація та встановлення коду:**
   * Обертанням енкодера обирається цифра для поточної позиції (`0..3`).
   * Натискання кнопки енкодера фіксує цифру та переходить до наступної позиції.
   * Після введення 4-ї цифри пароль зберігається в `unlock_code[]`, виставляється `is_code_set = true`, лунає сигнал успіху (`buzzer_success()`), і замок переходить у робочий режим.
2. **Перевірка коду та розблокування:**
   * Кожна спроба (до `tries = 3`) зчитує 4 цифри та порівнює їх із `unlock_code[]`.
   * За збігу всіх 4 цифр викликається `unlock()` (`is_locked = false`, `servo_open()`, `buzzer_success()`, лічильник спроб скидається).
   * За помилки викликається `next_try()` (`current_try++`, скидання буфера вводу, `buzzer_error()`).
3. **Керування кнопкою `BUTTON_PIN` (GPIO 18) при `is_code_set == true`:**
   * **Коли замок відкритий (`!is_locked`):** натискання закриває замок (`lock()`).
   * **Коли замок закритий (`is_locked`):** натискання скасовує поточне введення та переходить до наступної спроби (`next_try()`).
4. **Тривожне блокування (`current_try == tries + 1`):**
   * Після 3 невдалих спроб система переходить у режим `block()` — закривається сервопривід та вмикається сигнал тривоги `buzzer_alarm()`. Для відновлення роботи необхідне апаратне перезавантаження (Reset).

### 🔌 Схема підключення (Pinout)

| Компонент | Вивід компонента | Пін / лінія підключення | Примітка |
| :--- | :--- | :--- | :--- |
| **Кнопка (`BUTTON_PIN`)** | Контакт 1 | `GPIO 18` | Внутрішній pull-up (`GPIO_PULLUP_ENABLE`), спадний фронт (`NEGEDGE`) |
| **Кнопка (`BUTTON_PIN`)** | Контакт 2 | `GND` | Замикання на спільну землю |
| **Енкодер (`PCNT`)** | Канали A / B (CLK / DT) | `GPIO 7/5` | Апаратний підрахунок `PCNT` |
| **Енкодер (кнопка)** | SW | `GPIO 4` | Переривання переходу позиції (`encoder_button_isr`) |
| **Енкодер (живлення)** | VCC / GND | `3.3V` / `GND` | Живлення логіки та спільна земля |
| **Пасивний бузер** | Сигнал (+) / GND (-) | `GPIO 21` / `GND` | Керування через `LEDC` PWM |
| **Сервопривід** | Сигнал (PWM) | `GPIO 8` | Керування кутом повороту |
| **Сервопривід** | VCC / GND | Зовнішнє `5V` / спільний `GND` | Окреме живлення `5V` зі спільним `GND` з платою |

```text
Adafruit Metro ESP32-S3
├── GPIO 18    ---> Push Button ---> GND (internal pull-up)
├── GPIO 7/5   ---> Rotary Encoder A / B (PCNT)
├── GPIO 4     ---> Rotary Encoder Switch ---> GND
├── GPIO 21    ---> Passive Buzzer (+) ---> GND
├── GPIO 8     ---> Servo Signal (PWM)
├── 3.3V       ---> Encoder VCC
└── GND        ---> Common Ground (Button, Encoder, Buzzer, Servo, 5V PSU)
```

### 📁 Структура проєкту

```text
miniproject_safe/
├── include/
│   ├── buzzer.h                         # Заголовковий файл драйвера бузера
│   ├── encoder.h                        # Заголовковий файл драйвера енкодера
│   ├── pitches.h                        # Таблиця частот нот для звукових ефектів
│   ├── README
│   └── servo.h                          # Заголовковий файл драйвера сервопривода
├── lib/
│   └── README
├── src/
│   ├── buzzer.c                         # Генерація звукових сигналів через LEDC PWM
│   ├── CMakeLists.txt
│   ├── encoder.c                        # Драйвер поворотного енкодера на базі PCNT
│   ├── main.c                           # Головна логіка станів, обробка ISR та цикл опитування
│   └── servo.c                          # Керування положенням сервопривода
├── test/
├── .gitignore
├── CMakeLists.txt
├── platformio.ini                       # Конфігурація збірки PlatformIO (ESP-IDF)
├── README.md                            # Документація проєкту
└── sdkconfig.adafruit_metro_esp32s3     # Конфігурація SDK для Adafruit Metro ESP32-S3
```

---

## en English

An electronic combination lock (safe) based on the **Adafruit Metro ESP32-S3** microcontroller using the **ESP-IDF** framework and **PlatformIO** environment.

### ✨ Key Features

* **Dynamic Passcode Setup:** On first boot, the system prompts for a new 4-digit code and stores it as the active passcode.
* **Hardware Pulse Counter (PCNT):** Accurate rotary encoder step reading without missed pulses (`encoder.c`).
* **Button Debouncing:** Software interrupt filtering using the high-resolution `esp_timer_get_time()` timer (`200 ms` threshold).
* **Attempt Limiting System:** The user has **3 attempts** (`tries = 3`) to enter the correct code. Once all attempts are exhausted, the lock enters an alarm lockout mode (`block()`), requiring a hardware reboot.
* **Audio & Mechanical Feedback:**
  * A servo motor locks and unlocks the bolt (`servo_open()`, `servo_close()`).
  * A passive piezo buzzer plays success, error, and alarm tones via `LEDC` PWM (`pitches.h`).

### ⚙️ How It Works

1. **Initialization & Passcode Setup:**
   * Rotating the encoder selects the digit for the current position (`0..3`).
   * Pressing the encoder switch confirms the digit and advances to the next position.
   * Once the 4th digit is confirmed, the passcode is saved to `unlock_code[]`, `is_code_set = true` is set, a confirmation tone (`buzzer_success()`) plays, and the lock enters normal operation.
2. **Code Verification & Unlocking:**
   * Each attempt (up to `tries = 3`) reads 4 digits and compares them against `unlock_code[]`.
   * If all 4 digits match, `unlock()` is called (`is_locked = false`, `servo_open()`, `buzzer_success()`, and the attempt counter is reset).
   * On mismatch, `next_try()` is triggered (`current_try++`, input buffer cleared, `buzzer_error()`).
3. **`BUTTON_PIN` (GPIO 18) Control (`is_code_set == true`):**
   * **When unlocked (`!is_locked`):** Pressing the button locks the safe (`lock()`).
   * **When locked (`is_locked`):** Pressing the button cancels the current entry and advances to the next attempt (`next_try()`).
4. **Alarm Lockout (`current_try == tries + 1`):**
   * After 3 failed attempts, the system enters `block()` mode — the servo closes the lock and `buzzer_alarm()` sounds continuously. A hardware reset is required to restore operation.

### 🔌 Hardware Wiring (Pinout)

| Component | Component Pin | MCU Pin / Line | Notes |
| :--- | :--- | :--- | :--- |
| **Push Button (`BUTTON_PIN`)** | Terminal 1 | `GPIO 18` | Internal pull-up (`GPIO_PULLUP_ENABLE`), falling-edge trigger (`NEGEDGE`) |
| **Push Button (`BUTTON_PIN`)** | Terminal 2 | `GND` | Connected to common ground |
| **Rotary Encoder (`PCNT`)** | Channels A / B (CLK / DT) | `GPIO 7/5` | Hardware Pulse Counter (`PCNT`) |
| **Rotary Encoder (Switch)** | SW | `GPIO 4` | Position advance interrupt (`encoder_button_isr`) |
| **Rotary Encoder (Power)** | VCC / GND | `3.3V` / `GND` | Logic power supply and common ground |
| **Passive Buzzer** | Signal (+) / GND (-) | `GPIO 21` / `GND` | Driven via `LEDC` PWM |
| **Servo Motor** | Signal (PWM) | `GPIO 8` | Servo angle control |
| **Servo Motor** | VCC / GND | External `5V` / Common `GND` | Dedicated `5V` supply sharing common `GND` with the MCU board |

```text
Adafruit Metro ESP32-S3
├── GPIO 18    ---> Push Button ---> GND (internal pull-up)
├── GPIO 7/5   ---> Rotary Encoder A / B (PCNT)
├── GPIO 4     ---> Rotary Encoder Switch ---> GND
├── GPIO 21    ---> Passive Buzzer (+) ---> GND
├── GPIO 8     ---> Servo Signal (PWM)
├── 3.3V       ---> Encoder VCC
└── GND        ---> Common Ground (Button, Encoder, Buzzer, Servo, 5V PSU)
```

### 📁 Project Structure

```text
miniproject_safe/
├── include/
│   ├── buzzer.h                         # Buzzer driver header
│   ├── encoder.h                        # Rotary encoder driver header
│   ├── pitches.h                        # Musical note frequency definitions
│   ├── README
│   └── servo.h                          # Servo motor driver header
├── lib/
│   └── README
├── src/
│   ├── buzzer.c                         # Tone generation via LEDC PWM
│   ├── CMakeLists.txt
│   ├── encoder.c                        # PCNT-based rotary encoder driver
│   ├── main.c                           # Main state machine, ISRs, and control loop
│   └── servo.c                          # Servo motor position control
├── test/
├── .gitignore
├── CMakeLists.txt
├── platformio.ini                       # PlatformIO build configuration (ESP-IDF)
├── README.md                            # Project documentation
└── sdkconfig.adafruit_metro_esp32s3     # SDK configuration for Adafruit Metro ESP32-S3
```
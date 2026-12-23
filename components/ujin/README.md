esphome:
  name: "ujin-dimmer"
  friendly_name: "UJIN Dimmer Controller"

esp32:
  board: esp32dev
  framework:
    type: arduino

external_components:
  - source:
      type: local
      path: components
    components: [ujin]

uart:
  id: uart_0
  tx_pin: GPIO17
  rx_pin: GPIO16
  baud_rate: 9600
  stop_bits: 1
  data_bits: 8
  parity: NONE

# ✅ Отладка UART — полезно для диагностики
logger:
  level: DEBUG
  # Раскомментируйте для просмотра всех пакетов UART:
  # logs:
  #   uart_debug: DEBUG

# Основной компонент UJIN
ujin:
  id: ujin_dimmer
  uart_id: uart_0

# ============ Свет ============
light:
  - platform: ujin
    name: "Лампа 1"
    channel: 1
    ujin_id: ujin_dimmer
    restore_mode: RESTORE_DEFAULT_OFF

  - platform: ujin
    name: "Лампа 2"
    channel: 2
    ujin_id: ujin_dimmer
    restore_mode: RESTORE_DEFAULT_OFF

# ============ Бинарные сенсоры ============
binary_sensor:
  - platform: ujin
    name: "Внешний вход 1"
    input_type: external_input_1
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Внешний вход 2"
    input_type: external_input_2
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Любой внешний вход"
    input_type: any_external_input
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Диммирование CH1"
    input_type: dimmer1_enabled
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Диммирование CH2"
    input_type: dimmer2_enabled
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Канал 1 включен"
    input_type: channel1_on
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Канал 2 включен"
    input_type: channel2_on
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Питание только по фазе"
    input_type: power_phase_only
    ujin_id: ujin_dimmer

# ============ Текстовые сенсоры ============
text_sensor:
  - platform: ujin
    name: "Статус внешнего входа"
    text_type: external_input_status
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Режим работы (текст)"
    text_type: operation_mode
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Режим диммирования (текст)"
    text_type: dimming_mode
    ujin_id: ujin_dimmer

# ============ Переключатели ============
# ⚠️ restore_mode НЕ работает для UjinSwitch, т.к. C++ не публикует
#    начальное состояние в setup(). Убрано, чтобы не вводить в заблуждение.
switch:
  - platform: ujin
    name: "Звук кнопок"
    switch_type: buzzer
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Диммирование CH1 (switch)"
    switch_type: dimming_channel1
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Диммирование CH2 (switch)"
    switch_type: dimming_channel2
    ujin_id: ujin_dimmer

# ============ Числовые настройки ============
# ⚠️ step: 60 при max 65535 даёт 1092 шага — ок, но последнее значение
#    будет 65520, а не 65535. Для точного max используйте step: 1.
number:
  - platform: ujin
    name: "Таймер канала 1"
    setting: timer1
    min_value: 0
    max_value: 65535
    step: 1
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Таймер канала 2"
    setting: timer2
    min_value: 0
    max_value: 65535
    step: 1
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Мин. яркость CH1"
    setting: min_brightness1
    min_value: 0
    max_value: 10000
    step: 100
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Макс. яркость CH1"
    setting: max_brightness1
    min_value: 0
    max_value: 10000
    step: 100
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Мин. яркость CH2"
    setting: min_brightness2
    min_value: 0
    max_value: 10000
    step: 100
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Макс. яркость CH2"
    setting: max_brightness2
    min_value: 0
    max_value: 10000
    step: 100
    ujin_id: ujin_dimmer

# ============ Выбор режимов ============
# ⚠️ Опции задаются в C++ UjinSelect::setup(), а не в YAML.
#    YAML только выбирает тип.
select:
  - platform: ujin
    name: "Режим работы"
    select_type: operation_mode
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Режим диммирования"
    select_type: dimming_mode
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Чувствительность сенсора"
    select_type: touch_sensitivity
    ujin_id: ujin_dimmer

# ============ Кнопки ============
button:
  - platform: ujin
    name: "Короткий звук"
    button_type: beep_short
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Длинный звук"
    button_type: beep_long
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Кастомный звук"
    button_type: beep_custom
    duration: 0x80
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Сохранить конфиг"
    button_type: save_config
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Загрузить конфиг"
    button_type: load_config
    ujin_id: ujin_dimmer

# ============ API / OTA / WiFi ============
api:
  encryption:
    key: !secret api_encryption_key

ota:
  - platform: esphome
    password: !secret ota_password

wifi:
  ssid: !secret wifi_ssid
  password: !secret wifi_password
  ap:
    ssid: "Ujin-Dimmer Fallback"
    password: !secret ap_password

captive_portal:
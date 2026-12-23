``` yaml
uart:
  id: uart_0
  baud_rate: 115200
  rx_pin: 3
  tx_pin: 1
  data_bits: 8
  stop_bits: 1

ujin:
  id: ujin_dimmer
  uart_id: uart_0

light:
  - platform: ujin
    name: "Лампа 1"
    channel: 1
    ujin_id: ujin_dimmer
    restore_mode: RESTORE_DEFAULT_OFF
    id: light_dimmer1
    
  - platform: ujin
    name: "Лампа 2"
    channel: 2
    ujin_id: ujin_dimmer
    restore_mode: RESTORE_DEFAULT_OFF
    id: light_dimmer2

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

number:
  - platform: ujin
    name: "Таймер канала 1"
    setting: timer1
    min_value: 0
    max_value: 1092   # 18 ч 12 мин
    step: 1
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Таймер канала 2"
    setting: timer2
    min_value: 0
    max_value: 1092
    step: 1
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Мин. яркость CH1"
    setting: min_brightness1
    min_value: 0
    max_value: 100
    step: 1
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Макс. яркость CH1"
    setting: max_brightness1
    min_value: 0
    max_value: 100
    step: 1
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Мин. яркость CH2"
    setting: min_brightness2
    min_value: 0
    max_value: 100
    step: 1
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Макс. яркость CH2"
    setting: max_brightness2
    min_value: 0
    max_value: 100
    step: 1
    ujin_id: ujin_dimmer

select:
  - platform: ujin
    name: "Режим работы"
    select_type: operation_mode
    ujin_id: ujin_dimmer

  - platform: ujin
    name: "Режим диммирования"
    select_type: dimming_mode
    ujin_id: ujin_dimmer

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

``` 

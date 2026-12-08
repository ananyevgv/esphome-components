```
external_components:
  - source:
      type: local
      path: my_components  # Укажите путь к папке, где лежат файлы radsens
    components: [radsens]

radsens:
  id: my_radsens
  address: 0x66
  sensitivity: 105
  update_interval: 60s
  

sensor:
  - platform: radsens
    radsens_id: my_radsens
    dynamic_intensity:
      name: "RadSens Dynamic Intensity"
      id: radD
    static_intensity:
      name: "RadSens Static Intensity"
      id: radS
    counts_per_minute:
      name: "RadSens CPM"
      id: imp
    firmware_version:
      name: "RadSens Firmware"
 
  - platform: radsens
    radsens_id: my_radsens
    counts_per_polling:
      name: "RadSens Counts Per Polling"
    total_cpp:
      name: "RadSens Total Counts"
    radsens_max_cpm:
      name: "RadSens Max CPM"
    radsens_max_cpp:
      name: "RadSens Max CPP"
    max_cpm_timestamp:
      name: "RadSens Max CPM Time"
    max_cpp_timestamp:
      name: "RadSens Max CPP Time"
    
  - platform: radsens
    radsens_id: my_radsens
    uptime:
      name: "RadSens Uptime"
    accumulated_dose_ur:
      name: "RadSens Dose (uR)"
    accumulated_dose_msv:
      name: "RadSens Dose (mSv)"

switch:
  - platform: radsens
    control_high_voltage:
      name: "High Voltage Generator"
      id: hvg
      restore_mode: ALWAYS_ON
    control_led:
      name: "LED Indicator"
      id: led
      restore_mode: ALWAYS_ON
    control_low_power:
      name: "Low Power Mode"
      id: lpm
      restore_mode: ALWAYS_OFF
```

Dosimeter  ESPHome for Climateguard RadSens 1v2, 1v7, 2v7 +
==========
По мотивам 
https://github.com/med-lasers/Dosimeter_RadSens_NarodMon

Подключение
|ESP32            |RadSens          |
|-----------------|-----------------|
| GPIO21 | SDA to RadSens| 
| GPIO22 | SCL to RadSens|
| GPIO17 | pulse input from RadSens, + Buzzer| 
| GPIO2 | - Buzzer| 
| GPIO32 | + RadSens |
| GPIO0 | sleep|
| GPIO35|  wakeup|

<img src="https://github.com/ananyevgv/esphome-components/blob/main/components/RadSens/dosimeter.jpg" height="300" alt="Дозимер">

# ESPHome custom component sensor for Climateguard RadSens 1v2, 1v7, 2v7



## Known issues

#### RadSens 1v5
[1v5 boards workaround](https://github.com/maaad/RadSens1v2/issues/3#issuecomment-1289578773)



## References

[Official RadSens library by ClimateGuard](https://github.com/climateguard/RadSens)

[ESPHome Documentation](https://esphome.io/index.html)

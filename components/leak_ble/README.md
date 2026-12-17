```

external_components:
  - source:
      type: local
      path: my_components
    components: [ leak_ble ]

esp32_ble_tracker:
  scan_parameters:
    active: false
    duration: 32s
    interval: 320ms
    window: 310ms

leak_ble:
  - id: leak1
    mac_address: '01:00:5E:03:00:58'
    manufacturer_id: 0xFFFF

  - id: leak2
    mac_address: '01:00:5E:03:0C:4F'
    manufacturer_id: 0xFFFF

binary_sensor:
  - platform: leak_ble
    leak_ble_id: leak1
    leak:
      name: "Протечка"
    input:
      name: "leak1 input1"
    press:
      name: "leak1 press"
    long_press:
      name: "leak1 long press"
    very_long_press:
      name: "leak1 very long press"

  - platform: leak_ble
    leak_ble_id: leak2
    leak:
      name: "Протечка2"

sensor:
  - platform: leak_ble
    leak_ble_id: leak1
    battery:
      name: "leak1 battery"
    status:
      name: "leak1 status"

  - platform: leak_ble
    leak_ble_id: leak2
    battery:
      name: "leak2 battery"
    status:
      name: "leak2 status"

text_sensor:
  - platform: leak_ble
    leak_ble_id: leak1
    status:
      name: "leak1 status text"

  - platform: leak_ble
    leak_ble_id: leak2
    status:
      name: "leak2 status text"
```

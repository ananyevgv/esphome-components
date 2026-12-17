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

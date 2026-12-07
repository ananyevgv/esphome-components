# Ttgo t-display esp32 измерение напряжения батареи и уровня заряда 

```yaml
sensor:
  - platform: lilygo_t_battery
    id: battery_monitor
    enable_pin: GPIO14
    update_interval: 30s
 
    voltage:
      name: "Battery Voltage"
      accuracy_decimals: 2
      id: vbatt
      
    bus_voltage:
      name: "USB Voltage"
      accuracy_decimals: 2
      id: vbus
      
    level:
      name: "Battery Level"
      accuracy_decimals: 0
      id: batt
      

binary_sensor:
  - platform: template
    name: "Battery Charging"
    device_class: battery_charging
    lambda: |-
      if (id(usb_voltage).has_state() and id(usb_voltage).state > 4.2) {
        return true;
      } else {
        return false;
      }
```
<img src="https://github.com/ananyevgv/esphome-components/blob/main/components/lilygo_t_battery/bat.jpg" height="300" alt="liligo">

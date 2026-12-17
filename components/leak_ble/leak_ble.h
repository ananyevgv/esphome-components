#pragma once

#include "esphome/core/component.h"
#include "esphome/components/esp32_ble_tracker/esp32_ble_tracker.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/components/binary_sensor/binary_sensor.h"
#include "esphome/components/text_sensor/text_sensor.h"

namespace esphome {
namespace leak_ble {

class LeakBLE : public Component, public esp32_ble_tracker::ESPBTDeviceListener {
 public:
  void set_address(uint64_t address) { address_ = address; }
  void set_manufacturer_id(uint16_t id) { manufacturer_id_ = id; }

  void dump_config() override;
  bool parse_device(const esp32_ble_tracker::ESPBTDevice &device) override;

  void set_battery_sensor(sensor::Sensor *s) { battery_sensor_ = s; }
  void set_status_sensor(sensor::Sensor *s) { status_sensor_ = s; }
  void set_leak_sensor(binary_sensor::BinarySensor *b) { leak_sensor_ = b; }
  void set_input_sensor(binary_sensor::BinarySensor *b) { input_sensor_ = b; }
  void set_press_sensor(binary_sensor::BinarySensor *b) { press_sensor_ = b; }
  void set_long_press_sensor(binary_sensor::BinarySensor *b) { long_press_sensor_ = b; }
  void set_very_long_press_sensor(binary_sensor::BinarySensor *b) { very_long_press_sensor_ = b; }
  void set_status_text(text_sensor::TextSensor *t) { status_text_ = t; }

 protected:
  uint64_t address_{0};
  uint16_t manufacturer_id_{0xFFFF};

  sensor::Sensor *battery_sensor_{nullptr};
  sensor::Sensor *status_sensor_{nullptr};
  binary_sensor::BinarySensor *leak_sensor_{nullptr};
  binary_sensor::BinarySensor *input_sensor_{nullptr};
  binary_sensor::BinarySensor *press_sensor_{nullptr};
  binary_sensor::BinarySensor *long_press_sensor_{nullptr};
  binary_sensor::BinarySensor *very_long_press_sensor_{nullptr};
  text_sensor::TextSensor *status_text_{nullptr};
};

}  // namespace leak_ble
}  // namespace esphome
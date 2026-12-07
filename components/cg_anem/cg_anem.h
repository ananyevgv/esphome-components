#pragma once

#include "esphome/core/component.h"
#include "esphome/components/i2c/i2c.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/components/binary_sensor/binary_sensor.h"
#include "esphome/components/output/binary_output.h"

namespace esphome {
namespace cg_anem {

class CGAnemComponent : public PollingComponent, public i2c::I2CDevice {
 public:
  void setup() override;
  void update() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::DATA; }

  // Конфигурация
  void set_duct_area_cm2(float area) { duct_area_cm2_ = area; }
  void set_diameter_mm(float diameter) { diameter_mm_ = diameter; }
  void set_sleep_pin(output::BinaryOutput *pin) { sleep_pin_ = pin; }
  void set_enable_sleep(bool enable) { enable_sleep_ = enable; }

  // Сенсоры
  void set_ambient_temperature_sensor(sensor::Sensor *s) { ambient_temperature_sensor_ = s; }
  void set_hotend_temperature_sensor(sensor::Sensor *s) { hotend_temperature_sensor_ = s; }
  void set_temperature_difference_sensor(sensor::Sensor *s) { temperature_difference_sensor_ = s; }
  void set_heat_power_sensor(sensor::Sensor *s) { heat_power_sensor_ = s; }
  void set_air_flow_rate_sensor(sensor::Sensor *s) { air_flow_rate_sensor_ = s; }
  void set_air_consumption_sensor(sensor::Sensor *s) { air_consumption_sensor_ = s; }
  void set_min_air_flow_rate_sensor(sensor::Sensor *s) { min_air_flow_rate_sensor_ = s; }
  void set_max_air_flow_rate_sensor(sensor::Sensor *s) { max_air_flow_rate_sensor_ = s; }
  void set_supply_voltage_sensor(sensor::Sensor *s) { supply_voltage_sensor_ = s; }
  void set_firmware_version_sensor(sensor::Sensor *s) { firmware_version_sensor_ = s; }
  void set_duct_area_sensor(sensor::Sensor *s) { duct_area_sensor_ = s; }

  // Бинарные сенсоры
  void set_status_up_binary_sensor(binary_sensor::BinarySensor *b) { status_up_binary_sensor_ = b; }
  void set_status_ov_binary_sensor(binary_sensor::BinarySensor *b) { status_ov_binary_sensor_ = b; }
  void set_status_wdt_binary_sensor(binary_sensor::BinarySensor *b) { status_wdt_binary_sensor_ = b; }
  void set_status_incorrect_taring_binary_sensor(binary_sensor::BinarySensor *b) { status_incorrect_taring_binary_sensor_ = b; }
  void set_status_incorrect_taring_range_binary_sensor(binary_sensor::BinarySensor *b) { status_incorrect_taring_range_binary_sensor_ = b; }

  // Публичные методы
  void reset_min_max();

 protected:
  void read_status();
  bool read_data();
  float calculate_air_consumption(float wind_speed_mps);
  void publish_binary_sensor_state(binary_sensor::BinarySensor *sensor, bool state);

  // Конфигурация
  float duct_area_cm2_{0.0f};
  float diameter_mm_{0.0f};
  output::BinaryOutput *sleep_pin_{nullptr};
  bool enable_sleep_{false};

  // Внутреннее состояние
  uint8_t firmware_version_raw_{0};
  float firmware_version_{0.0f};

  // Сенсоры
  sensor::Sensor *ambient_temperature_sensor_{nullptr};
  sensor::Sensor *hotend_temperature_sensor_{nullptr};
  sensor::Sensor *temperature_difference_sensor_{nullptr};
  sensor::Sensor *heat_power_sensor_{nullptr};
  sensor::Sensor *air_flow_rate_sensor_{nullptr};
  sensor::Sensor *air_consumption_sensor_{nullptr};
  sensor::Sensor *min_air_flow_rate_sensor_{nullptr};
  sensor::Sensor *max_air_flow_rate_sensor_{nullptr};
  sensor::Sensor *supply_voltage_sensor_{nullptr};
  sensor::Sensor *firmware_version_sensor_{nullptr};
  sensor::Sensor *duct_area_sensor_{nullptr};

  binary_sensor::BinarySensor *status_up_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *status_ov_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *status_wdt_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *status_incorrect_taring_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *status_incorrect_taring_range_binary_sensor_{nullptr};
};

}  // namespace cg_anem
}  // namespace esphome
 protected:
  bool read_byte_reg_(uint8_t reg, uint8_t *data);
  float read_temperature_(uint8_t reg_h, uint8_t reg_l);
  float read_flow_rate_(uint8_t reg_h, uint8_t reg_l);

  float duct_area_{0.0f};
  uint8_t firmware_version_{0};
};

class CGAnemSensor : public sensor::Sensor, public PollingComponent {
 public:
  CGAnemSensor(CGAnem *parent, CGAnemField field) : parent_(parent), field_(field) {}
  void update() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::DATA; }

 protected:
  CGAnem *parent_;
  CGAnemField field_;
};

class CGAnemBinarySensor : public binary_sensor::BinarySensor, public PollingComponent {
 public:
  CGAnemBinarySensor(CGAnem *parent, CGAnemStatus status) : parent_(parent), status_(status) {}
  void update() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::DATA; }

 protected:
  CGAnem *parent_;
  CGAnemStatus status_;
};

}  // namespace cg_anem
}  // namespace esphome

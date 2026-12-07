#pragma once

#include "esphome/core/component.h"
#include "esphome/core/gpio.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/components/binary_sensor/binary_sensor.h"
#include "esphome/components/i2c/i2c.h"
#include "esphome/core/automation.h"

namespace esphome {
namespace cg_anem {

class CGAnemComponent : public PollingComponent, public i2c::I2CDevice {
 public:
  void setup() override;
  void dump_config() override;
  void update() override;

  float get_setup_priority() const override { return setup_priority::DATA; }

  // --- Настройка площади сечения ---
  // Явная площадь в см² (как в эталонной библиотеке)
  void set_duct_area(float area_cm2) {
    duct_area_cm2_ = area_cm2;
    diameter_mm_ = -1.0f;
  }
  // Альтернатива: диаметр в мм, площадь считается автоматически
  void set_diameter(float diameter_mm) {
    diameter_mm_ = diameter_mm;
    if (diameter_mm_ > 0) {
      float radius_cm = diameter_mm_ / 20.0f;
      duct_area_cm2_ = 3.14159265358979323846f * radius_cm * radius_cm;
    } else {
      duct_area_cm2_ = -1.0f;
    }
  }

  void set_sleep_pin(GPIOPin *pin) { sleep_pin_ = pin; }
  void set_enable_sleep(bool enable) { enable_sleep_ = enable; }

  void set_ambient_temperature_sensor(sensor::Sensor *s) { ambient_temperature_sensor_ = s; }
  void set_hotend_temperature_sensor(sensor::Sensor *s) { hotend_temperature_sensor_ = s; }
  void set_temperature_difference_sensor(sensor::Sensor *s) { temperature_difference_sensor_ = s; }
  void set_heat_power_sensor(sensor::Sensor *s) { heat_power_sensor_ = s; }
  void set_air_consumption_sensor(sensor::Sensor *s) { air_consumption_sensor_ = s; }
  void set_air_flow_rate_sensor(sensor::Sensor *s) { air_flow_rate_sensor_ = s; }
  void set_firmware_version_sensor(sensor::Sensor *s) { firmware_version_sensor_ = s; }
  void set_min_air_flow_rate_sensor(sensor::Sensor *s) { min_air_flow_rate_sensor_ = s; }
  void set_max_air_flow_rate_sensor(sensor::Sensor *s) { max_air_flow_rate_sensor_ = s; }
  void set_supply_voltage_sensor(sensor::Sensor *s) { supply_voltage_sensor_ = s; }
  void set_duct_area_sensor(sensor::Sensor *s) { duct_area_sensor_ = s; }

  void set_status_up_binary_sensor(binary_sensor::BinarySensor *s) { status_up_binary_sensor_ = s; }
  void set_status_ov_binary_sensor(binary_sensor::BinarySensor *s) { status_ov_binary_sensor_ = s; }
  void set_status_wdt_binary_sensor(binary_sensor::BinarySensor *s) { status_wdt_binary_sensor_ = s; }
  void set_status_incorrect_taring_binary_sensor(binary_sensor::BinarySensor *s) { status_incorrect_taring_binary_sensor_ = s; }
  void set_status_incorrect_taring_range_binary_sensor(binary_sensor::BinarySensor *s) { status_incorrect_taring_range_binary_sensor_ = s; }

  // Публичные методы для действий
  void reset_min_max();
  void set_i2c_address(uint8_t new_addr);

 protected:
  sensor::Sensor *ambient_temperature_sensor_{nullptr};
  sensor::Sensor *hotend_temperature_sensor_{nullptr};
  sensor::Sensor *temperature_difference_sensor_{nullptr};
  sensor::Sensor *heat_power_sensor_{nullptr};
  sensor::Sensor *air_consumption_sensor_{nullptr};
  sensor::Sensor *air_flow_rate_sensor_{nullptr};
  sensor::Sensor *firmware_version_sensor_{nullptr};
  sensor::Sensor *min_air_flow_rate_sensor_{nullptr};
  sensor::Sensor *max_air_flow_rate_sensor_{nullptr};
  sensor::Sensor *supply_voltage_sensor_{nullptr};
  sensor::Sensor *duct_area_sensor_{nullptr};

  binary_sensor::BinarySensor *status_up_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *status_ov_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *status_wdt_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *status_incorrect_taring_binary_sensor_{nullptr};
  binary_sensor::BinarySensor *status_incorrect_taring_range_binary_sensor_{nullptr};

  GPIOPin *sleep_pin_{nullptr};
  bool enable_sleep_{false};

  float diameter_mm_{-1.0f};
  float duct_area_cm2_{-1.0f};
  float firmware_version_{0.0f};
  uint8_t firmware_version_raw_{0};

 private:
  void read_status();
  bool read_data();
  void publish_binary_sensor_state(binary_sensor::BinarySensor *sensor, bool state);
  float calculate_air_consumption(float wind_speed_mps);
};


template<typename... Ts>
class SetDuctAreaAction : public Action<Ts...>, public Parented<CGAnemComponent> {
 public:
  TEMPLATABLE_VALUE(float, area)
  void play(Ts... x) override { this->parent_->set_duct_area(this->area_.value(x...)); }
};

template<typename... Ts>
class ResetMinMaxAction : public Action<Ts...>, public Parented<CGAnemComponent> {
 public:
  void play(Ts... x) override { this->parent_->reset_min_max(); }
};

template<typename... Ts>
class SetI2CAddressAction : public Action<Ts...>, public Parented<CGAnemComponent> {
 public:
  TEMPLATABLE_VALUE(uint8_t, address)
  void play(Ts... x) override { this->parent_->set_i2c_address(this->address_.value(x...)); }
};

}  // namespace cg_anem
}  // namespace esphome

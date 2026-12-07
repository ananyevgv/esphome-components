#pragma once
#include "esphome/core/component.h"
#include "esphome/core/hal.h"
#include "esphome/components/sensor/sensor.h"

#if defined(USE_ESP_IDF)
#include "esp_adc/adc_oneshot.h"
#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_cali_scheme.h"
#endif

namespace esphome {
namespace lilygo_t_battery {

class LilygotBattery : public PollingComponent {
 public:
  sensor::Sensor *voltage{nullptr};
  sensor::Sensor *bus_voltage{nullptr};
  sensor::Sensor *battery_level{nullptr};

  void setup() override;
  void update() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::DATA; }

  void set_sensor(sensor::Sensor *sensor) { sensor_ = sensor; }
  void set_enable_pin(GPIOPin *enable) { this->enable_pin_ = enable; }
  void set_voltage_sensor(sensor::Sensor *s) { voltage = s; }
  void set_bus_voltage_sensor(sensor::Sensor *s) { bus_voltage = s; }
  void set_battery_level_sensor(sensor::Sensor *s) { battery_level = s; }

 protected:
  sensor::Sensor *sensor_{nullptr};
  GPIOPin *enable_pin_{nullptr};

#if defined(USE_ESP_IDF)
  adc_oneshot_unit_handle_t adc_handle_{nullptr};
#endif

  int read_adc_raw_();              
  void update_battery_info_();
};

}  // namespace lilygo_t_battery
}  // namespace esphome
#pragma once

#include "esphome/core/component.h"
#include "esphome/components/i2c/i2c.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/components/binary_sensor/binary_sensor.h"

namespace esphome {
namespace cg_anem {

// Регистровые адреса
static const uint8_t I2C_REG_VERSION = 0x04;
static const uint8_t I2C_REG_WHO_I_AM = 0x05;
static const uint8_t I2C_REG_STATUS = 0x06;
static const uint8_t I2C_REG_WIND_H = 0x07;
static const uint8_t I2C_REG_WIND_L = 0x08;
static const uint8_t I2C_REG_SUPPLY_V = 0x0D;
static const uint8_t I2C_REG_PWR_WT = 0x0E;
static const uint8_t I2C_REG_TEMP_COLD_H = 0x10;
static const uint8_t I2C_REG_TEMP_COLD_L = 0x11;
static const uint8_t I2C_REG_TEMP_HOT_H = 0x12;
static const uint8_t I2C_REG_TEMP_HOT_L = 0x13;
static const uint8_t I2C_REG_ADDRESS = 0x20;
static const uint8_t I2C_REG_WIND_MAX_H = 0x21;
static const uint8_t I2C_REG_WIND_MAX_L = 0x22;
static const uint8_t I2C_REG_WIND_MIN_H = 0x23;
static const uint8_t I2C_REG_WIND_MIN_L = 0x24;
static const uint8_t I2C_REG_RESET_WIND = 0x25;

// Биты статуса
static const uint8_t STUP = 0x0;
static const uint8_t STOV = 0x1;
static const uint8_t STWDT = 0x5;

// Имена полей для обёрток
enum class CGAnemField : uint8_t {
  AIR_FLOW = 0,
  AMBIENT_TEMPERATURE,
  HOTEND_TEMPERATURE,
  VOLTAGE,
  HEAT_POWER,
  MIN_FLOW,
  MAX_FLOW,
  CONSUMPTION,
};

enum class CGAnemStatus : uint8_t {
  UP = 0,
  OV,
  WDT,
};

class CGAnem : public Component, public i2c::I2CDevice {
 public:
  void setup() override;
  void update() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::DATA; }

  void set_duct_area(float area) { duct_area_ = area; }

  // «Сырые» данные
  float air_flow_rate_{-255.0f};
  float ambient_temperature_{-255.0f};
  float hotend_temperature_{-255.0f};
  float voltage_supply_{-255.0f};
  float heat_power_{-255.0f};
  float min_air_flow_rate_{-255.0f};
  float max_air_flow_rate_{-255.0f};
  float air_consumption_{-255.0f};
  bool status_up_{false};
  bool status_ov_{false};
  bool status_wdt_{false};

  // Геттеры для обёрток
  float get_float_field(CGAnemField f) const;
  bool get_status_field(CGAnemStatus s) const;

  // Управляющие методы
  bool set_i2c_address(uint8_t new_addr);
  bool reset_min_max_values();
  bool enable_wdt();
  bool disable_wdt();

 protected:
  bool read_byte_reg_(uint8_t reg, uint8_t *data);
  float read_temperature_(uint8_t reg_h, uint8_t reg_l);
  float read_flow_rate_(uint8_t reg_h, uint8_t reg_l);

  float duct_area_{0.0f};
  uint8_t firmware_version_{0};
};

// Обёртка «сенсор»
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

// Обёртка «бинарный сенсор»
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

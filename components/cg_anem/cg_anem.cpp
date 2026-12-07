#include "cg_anem.h"
#include "esphome/core/log.h"

namespace esphome {
namespace cg_anem {

static const char *TAG = "cg_anem";

// ================= CGAnem =================

void CGAnem::setup() {
  uint8_t chip_id = 0;
  if (!this->read_byte_reg_(I2C_REG_WHO_I_AM, &chip_id)) {
    ESP_LOGE(TAG, "Не удалось связаться с CG-Anem");
    this->mark_failed();
    return;
  }
  uint8_t ver = 0;
  if (this->read_byte_reg_(I2C_REG_VERSION, &ver)) {
    firmware_version_ = ver;
    ESP_LOGI(TAG, "Версия прошивки CG-Anem: %.1f", ver / 10.0f);
  }
}

void CGAnem::update() {
  uint8_t status_reg = 0;
  if (this->read_byte_reg_(I2C_REG_STATUS, &status_reg)) {
    status_up_ = status_reg & (1 << STUP);
    status_ov_ = status_reg & (1 << STOV);
    status_wdt_ = status_reg & (1 << STWDT);
  }

  ambient_temperature_ = read_temperature_(I2C_REG_TEMP_COLD_H, I2C_REG_TEMP_COLD_L);
  hotend_temperature_ = read_temperature_(I2C_REG_TEMP_HOT_H, I2C_REG_TEMP_HOT_L);
  air_flow_rate_ = read_flow_rate_(I2C_REG_WIND_H, I2C_REG_WIND_L);

  if (duct_area_ > -0.01f && air_flow_rate_ != -255.0f) {
    air_consumption_ = 6 * air_flow_rate_ * duct_area_ * 0.06f;
  } else {
    air_consumption_ = -255.0f;
  }

  uint8_t supply_raw = 0;
  if (this->read_byte_reg_(I2C_REG_SUPPLY_V, &supply_raw))
    voltage_supply_ = supply_raw / 10.0f;

  uint8_t pwr_raw = 0;
  if (this->read_byte_reg_(I2C_REG_PWR_WT, &pwr_raw))
    heat_power_ = (pwr_raw * 1.36125f) / 255.0f;

  if (firmware_version_ >= 10) {
    min_air_flow_rate_ = read_flow_rate_(I2C_REG_WIND_MIN_H, I2C_REG_WIND_MIN_L);
    max_air_flow_rate_ = read_flow_rate_(I2C_REG_WIND_MAX_H, I2C_REG_WIND_MAX_L);
  }
}

void CGAnem::dump_config() {
  ESP_LOGCONFIG(TAG, "CG-Anem:");
  ESP_LOGCONFIG(TAG, "  Адрес: 0x%02X", this->address_);
  ESP_LOGCONFIG(TAG, "  Площадь воздуховода: %.4f", duct_area_);
  ESP_LOGCONFIG(TAG, "  Версия прошивки: %.1f", firmware_version_ / 10.0f);
}

float CGAnem::get_float_field(CGAnemField f) const {
  switch (f) {
    case CGAnemField::AIR_FLOW: return air_flow_rate_;
    case CGAnemField::AMBIENT_TEMPERATURE: return ambient_temperature_;
    case CGAnemField::HOTEND_TEMPERATURE: return hotend_temperature_;
    case CGAnemField::VOLTAGE: return voltage_supply_;
    case CGAnemField::HEAT_POWER: return heat_power_;
    case CGAnemField::MIN_FLOW: return min_air_flow_rate_;
    case CGAnemField::MAX_FLOW: return max_air_flow_rate_;
    case CGAnemField::CONSUMPTION: return air_consumption_;
  }
  return -255.0f;
}

bool CGAnem::get_status_field(CGAnemStatus s) const {
  switch (s) {
    case CGAnemStatus::UP: return status_up_;
    case CGAnemStatus::OV: return status_ov_;
    case CGAnemStatus::WDT: return status_wdt_;
  }
  return false;
}

bool CGAnem::read_byte_reg_(uint8_t reg, uint8_t *data) {
  return this->read_byte(reg, data);
}

float CGAnem::read_temperature_(uint8_t reg_h, uint8_t reg_l) {
  uint8_t raw[2];
  if (this->read_byte(reg_h, &raw[0]) && this->read_byte(reg_l, &raw[1])) {
    int16_t tmp = (raw[0] << 8) | raw[1];
    return tmp / 10.0f;
  }
  return -255.0f;
}

float CGAnem::read_flow_rate_(uint8_t reg_h, uint8_t reg_l) {
  uint8_t raw[2];
  if (this->read_byte(reg_h, &raw[0]) && this->read_byte(reg_l, &raw[1])) {
    return ((raw[0] << 8) | raw[1]) / 10.0f;
  }
  return -255.0f;
}

bool CGAnem::set_i2c_address(uint8_t new_addr) {
  if (new_addr > 0x04 && new_addr <= 0x75)
    return this->write_byte(I2C_REG_ADDRESS, new_addr);
  return false;
}

bool CGAnem::reset_min_max_values() {
  if (firmware_version_ >= 10)
    return this->write_byte(I2C_REG_RESET_WIND, 0x01);
  return false;
}

bool CGAnem::enable_wdt() { return this->write_byte(I2C_REG_STATUS, 0x10); }
bool CGAnem::disable_wdt() { return this->write_byte(I2C_REG_STATUS, 0x00); }

// ================= CGAnemSensor =================

void CGAnemSensor::update() {
  if (this->parent_ == nullptr)
    return;
  float v = this->parent_->get_float_field(this->field_);
  if (v != -255.0f)
    this->publish_state(v);
}

void CGAnemSensor::dump_config() {
  ESP_LOGCONFIG(TAG, "CG-Anem Sensor:");
  LOG_SENSOR("  ", "Value", this);
}

// ================= CGAnemBinarySensor =================

void CGAnemBinarySensor::update() {
  if (this->parent_ == nullptr)
    return;
  this->publish_state(this->parent_->get_status_field(this->status_));
}

void CGAnemBinarySensor::dump_config() {
  ESP_LOGCONFIG(TAG, "CG-Anem Binary Sensor:");
  LOG_BINARY_SENSOR("  ", "Status", this);
}

}  // namespace cg_anem
}  // namespace esphome

#include "cg_anem.h"
#include "esphome/core/log.h"

namespace esphome {
namespace cg_anem {

static const char *const TAG = "cg_anem.sensor";

// Регистры устройства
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
static const uint8_t I2C_REG_DT_H = 0x14;
static const uint8_t I2C_REG_DT_L = 0x15;
static const uint8_t I2C_REG_ADDRESS = 0x20;
static const uint8_t I2C_REG_WIND_MAX_H = 0x21;
static const uint8_t I2C_REG_WIND_MAX_L = 0x22;
static const uint8_t I2C_REG_WIND_MIN_H = 0x23;
static const uint8_t I2C_REG_WIND_MIN_L = 0x24;
static const uint8_t I2C_REG_RESET_WIND = 0x25;

// Биты статуса
static const uint8_t STATUS_UNSTEADY_PROCESS = 0x01;
static const uint8_t STATUS_OVERVOLTAGE = 0x02;
static const uint8_t STATUS_WATCHDOG_TIMER = 0x20;
static const uint8_t STATUS_INCORRECT_TARING = 0x40;
static const uint8_t STATUS_INCORRECT_TARING_RANGE = 0x80;

static const float ERROR_VALUE = -255.0f;

void CGAnemComponent::setup() {
  ESP_LOGCONFIG(TAG, "Setting up CG Anem sensor...");

  if (sleep_pin_ != nullptr) {
    sleep_pin_->setup();
    sleep_pin_->digital_write(enable_sleep_);
    ESP_LOGI(TAG, "Sleep pin configured: enable_sleep=%s", enable_sleep_ ? "true" : "false");
  }

  uint8_t version_raw = 0;
  if (!this->read_byte(I2C_REG_VERSION, &version_raw)) {
    ESP_LOGE(TAG, "Failed to communicate with CG Anem");
    this->mark_failed();
    return;
  }

  firmware_version_raw_ = version_raw;
  firmware_version_ = version_raw / 10.0f;
  ESP_LOGI(TAG, "CG Anem firmware version: %.1f", firmware_version_);

  if (firmware_version_sensor_ != nullptr) {
    firmware_version_sensor_->publish_state(firmware_version_);
  }

  if (duct_area_cm2_ > 0) {
    ESP_LOGI(TAG, "Duct area: %.2f cm²", duct_area_cm2_);
    if (duct_area_sensor_ != nullptr) {
      duct_area_sensor_->publish_state(duct_area_cm2_);
    }
  } else {
    ESP_LOGW(TAG, "Duct area not set - air consumption will be unavailable");
  }

  ESP_LOGI(TAG, "CG Anem sensor initialized");
}

void CGAnemComponent::dump_config() {
  ESP_LOGCONFIG(TAG, "CG Anem Sensor:");
  LOG_I2C_DEVICE(this);
  ESP_LOGCONFIG(TAG, "  Firmware version: %.1f", firmware_version_);

  if (duct_area_cm2_ > 0) {
    if (diameter_mm_ > 0) {
      ESP_LOGCONFIG(TAG, "  Duct diameter: %.1f mm", diameter_mm_);
    }
    ESP_LOGCONFIG(TAG, "  Duct area: %.2f cm²", duct_area_cm2_);
  }

  if (sleep_pin_ != nullptr) {
    ESP_LOGCONFIG(TAG, "  Sleep pin: configured, Enabled: %s", enable_sleep_ ? "yes" : "no");
  }

  LOG_UPDATE_INTERVAL(this);

  LOG_SENSOR("  ", "Ambient temperature", ambient_temperature_sensor_);
  LOG_SENSOR("  ", "Hotend temperature", hotend_temperature_sensor_);
  LOG_SENSOR("  ", "Temperature difference", temperature_difference_sensor_);
  LOG_SENSOR("  ", "Heat power", heat_power_sensor_);
  LOG_SENSOR("  ", "Air flow rate", air_flow_rate_sensor_);
  LOG_SENSOR("  ", "Air consumption", air_consumption_sensor_);
  LOG_SENSOR("  ", "Min air flow rate", min_air_flow_rate_sensor_);
  LOG_SENSOR("  ", "Max air flow rate", max_air_flow_rate_sensor_);
  LOG_SENSOR("  ", "Supply voltage", supply_voltage_sensor_);
  LOG_SENSOR("  ", "Firmware version", firmware_version_sensor_);
  LOG_SENSOR("  ", "Duct area", duct_area_sensor_);
}

void CGAnemComponent::publish_binary_sensor_state(binary_sensor::BinarySensor *sensor, bool state) {
  if (sensor != nullptr) {
    sensor->publish_state(state);
  }
}

float CGAnemComponent::calculate_air_consumption(float wind_speed_mps) {
  if (duct_area_cm2_ <= 0 || wind_speed_mps == ERROR_VALUE) {
    return ERROR_VALUE;
  }
  return wind_speed_mps * duct_area_cm2_ * 0.36f;
}

void CGAnemComponent::reset_min_max() {
  if (firmware_version_raw_ >= 10) {
    if (!this->write_byte(I2C_REG_RESET_WIND, 0x01)) {
      ESP_LOGW(TAG, "Failed to reset min/max values");
    } else {
      ESP_LOGI(TAG, "Min/max values reset");
    }
  } else {
    ESP_LOGW(TAG, "reset_min_max not supported by firmware %.1f", firmware_version_);
  }
}

void CGAnemComponent::set_i2c_address(uint8_t new_address) {
  if (new_address <= 0x04 || new_address > 0x75) {
    ESP_LOGW(TAG, "Invalid I2C address 0x%02X (allowed 0x05..0x75)", new_address);
    return;
  }

  // Защита: не писать тот же адрес
  if (new_address == this->address_) {
    ESP_LOGW(TAG, "New address 0x%02X equals current address, skipping", new_address);
    return;
  }

  if (!this->write_byte(I2C_REG_ADDRESS, new_address)) {
    ESP_LOGE(TAG, "Failed to write new I2C address 0x%02X", new_address);
    return;
  }

  ESP_LOGI(TAG, "I2C address written to sensor: 0x%02X", new_address);

  // КРИТИЧНО: обновить внутренний адрес, иначе следующие чтения
  // пойдут по старому адресу → нет ACK → Wire зависает → bootloop
  this->address_ = new_address;

  ESP_LOGW(TAG, "Address change takes effect immediately. "
                "Update 'address:' in YAML to 0x%02X and reflash ESP.", new_address);
}

void CGAnemComponent::read_status() {
  uint8_t status = 0;
  if (!this->read_byte(I2C_REG_STATUS, &status)) {
    ESP_LOGW(TAG, "Failed to read status register");
    return;
  }

  publish_binary_sensor_state(status_up_binary_sensor_, (status & STATUS_UNSTEADY_PROCESS) != 0);
  publish_binary_sensor_state(status_ov_binary_sensor_, (status & STATUS_OVERVOLTAGE) != 0);
  publish_binary_sensor_state(status_wdt_binary_sensor_, (status & STATUS_WATCHDOG_TIMER) != 0);
  publish_binary_sensor_state(status_incorrect_taring_binary_sensor_, (status & STATUS_INCORRECT_TARING) != 0);
  publish_binary_sensor_state(status_incorrect_taring_range_binary_sensor_,
                              (status & STATUS_INCORRECT_TARING_RANGE) != 0);

  // Логируем только при смене состояния, чтобы не спамить
  bool unsteady = (status & STATUS_UNSTEADY_PROCESS) != 0;
  if (unsteady && !last_unsteady_) {
    ESP_LOGW(TAG, "Sensor entered unsteady process - measurements may be stale");
  } else if (!unsteady && last_unsteady_) {
    ESP_LOGI(TAG, "Sensor left unsteady process - measurements are ready");
  }
  last_unsteady_ = unsteady;
}

bool CGAnemComponent::read_data() {
  bool success = true;

  // Температура холодного щупа
  uint8_t temp_h = 0, temp_l = 0;
  float ambient_temp = ERROR_VALUE;
  if (this->read_byte(I2C_REG_TEMP_COLD_H, &temp_h) &&
      this->read_byte(I2C_REG_TEMP_COLD_L, &temp_l)) {
    int16_t temp_raw = (temp_h << 8) | temp_l;
    ambient_temp = temp_raw / 10.0f;
    if (ambient_temperature_sensor_ != nullptr) {
      ambient_temperature_sensor_->publish_state(ambient_temp);
    }
  } else {
    success = false;
  }

  // Температура горячего щупа
  uint8_t hot_h = 0, hot_l = 0;
  float hotend_temp = ERROR_VALUE;
  if (this->read_byte(I2C_REG_TEMP_HOT_H, &hot_h) &&
      this->read_byte(I2C_REG_TEMP_HOT_L, &hot_l)) {
    int16_t hot_raw = (hot_h << 8) | hot_l;
    hotend_temp = hot_raw / 10.0f;
    if (hotend_temperature_sensor_ != nullptr) {
      hotend_temperature_sensor_->publish_state(hotend_temp);
    }
  } else {
    success = false;
  }

  // Разность температур
  uint8_t dt_h = 0, dt_l = 0;
  if (this->read_byte(I2C_REG_DT_H, &dt_h) &&
      this->read_byte(I2C_REG_DT_L, &dt_l)) {
    int16_t dt_raw = (dt_h << 8) | dt_l;
    float temp_diff = dt_raw / 10.0f;
    if (temperature_difference_sensor_ != nullptr) {
      temperature_difference_sensor_->publish_state(temp_diff);
    }
  }

  // Скорость воздуха
  uint8_t wind_h = 0, wind_l = 0;
  float wind_speed = ERROR_VALUE;
  if (this->read_byte(I2C_REG_WIND_H, &wind_h) &&
      this->read_byte(I2C_REG_WIND_L, &wind_l)) {
    int16_t wind_raw = (wind_h << 8) | wind_l;
    wind_speed = wind_raw / 10.0f;
    if (air_flow_rate_sensor_ != nullptr) {
      air_flow_rate_sensor_->publish_state(wind_speed);
    }
  } else {
    success = false;
  }

  // Min/Max (прошивка >= 1.0, т.е. raw >= 10)
  if (firmware_version_raw_ >= 10) {
    uint8_t min_h = 0, min_l = 0, max_h = 0, max_l = 0;

    if (this->read_byte(I2C_REG_WIND_MIN_H, &min_h) &&
        this->read_byte(I2C_REG_WIND_MIN_L, &min_l)) {
      int16_t min_raw = (min_h << 8) | min_l;
      if (min_air_flow_rate_sensor_ != nullptr) {
        min_air_flow_rate_sensor_->publish_state(min_raw / 10.0f);
      }
    }

    if (this->read_byte(I2C_REG_WIND_MAX_H, &max_h) &&
        this->read_byte(I2C_REG_WIND_MAX_L, &max_l)) {
      int16_t max_raw = (max_h << 8) | max_l;
      if (max_air_flow_rate_sensor_ != nullptr) {
        max_air_flow_rate_sensor_->publish_state(max_raw / 10.0f);
      }
    }
  }

  // Напряжение питания
  uint8_t supply_v = 0;
  if (this->read_byte(I2C_REG_SUPPLY_V, &supply_v)) {
    if (supply_voltage_sensor_ != nullptr) {
      supply_voltage_sensor_->publish_state(supply_v / 10.0f);
    }
  }

  // Мощность нагрева (формула производителя, не подтверждена эталонной библиотекой)
  uint8_t power = 0;
  if (this->read_byte(I2C_REG_PWR_WT, &power)) {
    if (heat_power_sensor_ != nullptr) {
      heat_power_sensor_->publish_state((power * 1.36125f) / 255.0f);
    }
  }

  // Расход воздуха
  if (air_consumption_sensor_ != nullptr && wind_speed != ERROR_VALUE) {
    float consumption = calculate_air_consumption(wind_speed);
    if (consumption != ERROR_VALUE) {
      air_consumption_sensor_->publish_state(consumption);
    }
  }

  return success;
}

void CGAnemComponent::update() {
  read_status();

  if (!read_data()) {
    ESP_LOGW(TAG, "Failed to read sensor data");
    this->status_set_warning();
  } else {
    this->status_clear_warning();
  }
}

}  // namespace cg_anem
}  // namespace esphome

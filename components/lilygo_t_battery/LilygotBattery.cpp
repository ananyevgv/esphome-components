#include "LilygotBattery.h"
#include "esphome/core/log.h"

namespace esphome {
namespace lilygo_t_battery {

static const char *const TAG = "lilygo";
#if defined(USE_ESP_IDF)
static const adc_channel_t ADC_CHANNEL = ADC_CHANNEL_6;  // GPIO34 = ADC1_CH6
#endif

void LilygotBattery::setup() {
#if defined(USE_ESP_IDF)
  adc_oneshot_unit_init_cfg_t init_config = {
      .unit_id = ADC_UNIT_1,
  };
  esp_err_t err = adc_oneshot_new_unit(&init_config, &adc_handle_);
  if (err != ESP_OK) {
    ESP_LOGE(TAG, "ADC init failed: %s", esp_err_to_name(err));
    this->mark_failed();
    return;
  }
  adc_oneshot_chan_cfg_t config = {
      .atten = ADC_ATTEN_DB_12,
      .bitwidth = ADC_BITWIDTH_DEFAULT,
  };
  adc_oneshot_config_channel(adc_handle_, ADC_CHANNEL, &config);
#endif
  if (this->enable_pin_ != nullptr) {
    this->enable_pin_->setup();
    this->enable_pin_->digital_write(false);
  }
}

void LilygotBattery::dump_config() {
  ESP_LOGCONFIG(TAG, "lilygo:");
  LOG_SENSOR("  ", "USB voltage", this->bus_voltage);
  LOG_SENSOR("  ", "Battery charge", this->battery_level);
  LOG_SENSOR("  ", "Battery voltage", this->voltage);
  LOG_UPDATE_INTERVAL(this);
}

int LilygotBattery::read_adc_raw_() {
#if defined(USE_ESP_IDF)
  int raw = 0;
  esp_err_t err = adc_oneshot_read(adc_handle_, ADC_CHANNEL, &raw);
  if (err != ESP_OK) {
    ESP_LOGW(TAG, "ADC read failed: %s", esp_err_to_name(err));
    return 0;
  }
  return raw;
#else
  // fallback: если вдруг Arduino-сборка
  extern int analogRead(uint8_t);
  return analogRead(34);
#endif
}

void LilygotBattery::update() {
  // wait for voltage to stabilise
  delay(1);
  this->update_battery_info_();
}

void LilygotBattery::update_battery_info_() {
  // 1) Первое чтение "как есть"
  // Если задан внешний sensor_ — берём его состояние (аналог analogRead(34))
  int raw = 0;
  if (this->sensor_ != nullptr && this->sensor_->has_state()) {
    // Если внешний сенсор отдаёт вольты (как adc_raw в YAML), переводим обратно в raw
    // adc_raw в YAML: (raw/4095)*3.3 -> вольты на пине. Тогда raw = state/3.3*4095
    raw = (int)((this->sensor_->state / 3.3f) * 4095.0f);
  } else {
    raw = this->read_adc_raw_();
  }

  float vb = (float)raw;
  // Восстанавливаем формулу: bus = (vb / 4095.0) * 7.26
  // Здесь vb — сырое значение 0..4095, 7.26 — коэффициент пересчёта
  float bus = (vb / 4095.0f) * 7.26f;

  int level = 0;
  float battery_voltage;

  if (bus > 0) {
    level = (int)((1.0f - (4.75f - bus) / (4.75f - 4.2f)) * 100.0f);
    battery_voltage = 0.0f;
  } else {
    if (this->enable_pin_ != nullptr) {
      this->enable_pin_->digital_write(true);
      delay(10);
    }

    int raw2 = 0;
    if (this->sensor_ != nullptr && this->sensor_->has_state()) {
      raw2 = (int)((this->sensor_->state / 3.3f) * 4095.0f);
    } else {
      raw2 = this->read_adc_raw_();
    }

    if (this->enable_pin_ != nullptr) {
      this->enable_pin_->digital_write(false);
    }

    battery_voltage = ((float)raw2 / 4095.0f) * 7.26f;
    level = (int)((1.0f - (4.0f - battery_voltage) / (4.0f - 3.25f)) * 100.0f);
  }

  if (level > 100) level = 100;
  if (level < 0) level = 0;

  ESP_LOGD(TAG, "USB voltage: %.2f V", bus);
  ESP_LOGD(TAG, "Battery charge: %d %%", level);
  ESP_LOGD(TAG, "Battery voltage: %.2f V", battery_voltage);

  if (this->bus_voltage != nullptr)   this->bus_voltage->publish_state(bus);
  if (this->battery_level != nullptr) this->battery_level->publish_state(level);
  if (this->voltage != nullptr)       this->voltage->publish_state(battery_voltage);
}

}  // namespace lilygo_t_battery
}  // namespace esphome
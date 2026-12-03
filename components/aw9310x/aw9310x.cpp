#include "aw9310x.h"
#include "aw9310x_reg.h"
#include "esphome/core/log.h"
#include "esphome/core/hal.h"
#include <cstring>
#include <inttypes.h>   // PRId32, PRIu32 для int32_t/uint32_t

namespace esphome {
namespace aw9310x {

static const char *const TAG = "aw9310x";

#define AW9310X_ACTIVE_MODE     1
#define AW9310X_SLEEP_MODE      2
#define AW9310X_DEEPSLEEP_MODE  3
#define AW9310X_CHANNEL_MAX     5

// Официальный AWINIC: AW9310X_DIFF_PROX_MIN/MAX (aw9310x.h)
static constexpr int32_t DIFF_PROX_MIN = 0;
static constexpr int32_t DIFF_PROX_MAX = 1000000;

void AW9310XComponent::setup() {
  ESP_LOGCONFIG(TAG, "Setting up AW9310X Touch Sensor...");

  if (!this->read_chip_id()) {
    ESP_LOGE(TAG, "Failed to read chip ID");
    this->mark_failed();
    return;
  }
  ESP_LOGI(TAG, "Chip ID verified");

  if (!this->sw_reset()) {
    ESP_LOGE(TAG, "Software reset failed");
    this->mark_failed();
    return;
  }

  if (!this->param_load_defaults()) {
    ESP_LOGE(TAG, "Failed to load default parameters");
    this->mark_failed();
    return;
  }

  // Официальный aw9310x_auto_cali() НЕ ждёт никакого бита — просто делает
  // read-modify-write SCANCTRL0 и сразу возвращает AW_OK. См. aw9310x.c.
  if (!this->auto_cali()) {
    ESP_LOGE(TAG, "Auto calibration failed");
    this->mark_failed();
    return;
  }

  // Пороги ставим ТОЛЬКО для включённых каналов — иначе перезапишем
  // дефолтные PROXTH0_CH3/CH4 = 0 (каналы 3/4 по умолчанию выключены).
  this->set_threshold_values();

  this->old_mode_ = AW9310X_SLEEP_MODE;
  this->operation_mode_set(AW9310X_ACTIVE_MODE);

  // Дать чипу время на первый цикл сканирования
  delay(50);

  if (this->interrupt_pin_ != nullptr) {
    this->last_interrupt_state_ = this->interrupt_pin_->digital_read();
  }

  ESP_LOGI(TAG, "AW9310X initialized successfully (threshold=%" PRId32 ")", this->threshold_);
}

void AW9310XComponent::dump_config() {
  ESP_LOGCONFIG(TAG, "AW9310X Touch Sensor:");
  LOG_I2C_DEVICE(this);

  if (this->interrupt_pin_ != nullptr) {
    ESP_LOGCONFIG(TAG, "  Interrupt Pin: %d", this->interrupt_pin_->get_pin());
  }

  ESP_LOGCONFIG(TAG, "  Threshold: %" PRId32, this->threshold_);
  ESP_LOGCONFIG(TAG, "  Release factor: %.2f (off_th = %" PRId32 ")",
                RELEASE_FACTOR, (int32_t)(this->threshold_ * RELEASE_FACTOR));
  ESP_LOGCONFIG(TAG, "  Debounce count: %u", (unsigned)DEBOUNCE_COUNT);
  ESP_LOGCONFIG(TAG, "  Enabled Channels:");
  for (auto ch : this->enabled_channels_) {
    ESP_LOGCONFIG(TAG, "    - Channel %d", ch);
  }

  if (this->is_failed()) {
    ESP_LOGE(TAG, "  Setup failed!");
  }
}

void AW9310XComponent::loop() {
  auto poll = [this]() {
    // HOSTIRQSRC: 0x4 = approach, 0x2/0xa = far away (см. aw9310x.c).
    uint32_t irq = 0;
    if (this->read_register(REG_HOSTIRQSRC, &irq)) {
      ESP_LOGV(TAG, "HOSTIRQSRC=0x%08X", (unsigned)irq);
    }

    // STAT0 — 4 байта статуса порогов (по каналу на байт), НЕ битовая маска.
    uint32_t stat = 0;
    if (this->read_register(REG_STAT0, &stat)) {
      ESP_LOGV(TAG, "STAT0=0x%08X (ch0..3: 0x%02X 0x%02X 0x%02X 0x%02X)",
               (unsigned)stat,
               (unsigned)(stat & 0xFF),
               (unsigned)((stat >> 8) & 0xFF),
               (unsigned)((stat >> 16) & 0xFF),
               (unsigned)((stat >> 24) & 0xFF));
    }

    int32_t diff[AW9310X_CHANNEL_MAX] = {0};
    if (this->read_diff(diff)) {
      this->update_touch_states(diff);
    }
  };

  if (this->interrupt_pin_ != nullptr) {
    // INTN — open-drain, активный НИЗКИЙ. Idle = high.
    bool current_state = this->interrupt_pin_->digital_read();
    if (!current_state && this->last_interrupt_state_) {
      ESP_LOGD(TAG, "Interrupt triggered (INTN low)");
      poll();
    }
    this->last_interrupt_state_ = current_state;
  } else {
    static uint32_t last_poll = 0;
    uint32_t now = millis();
    // 20 мс -> 50 Гц. Если дребезг остаётся — увеличьте до 50-100 мс.
    if (now - last_poll > 20) {
      last_poll = now;
      poll();
    }
  }
}

bool AW9310XComponent::read_register(uint16_t reg, uint32_t *value) {
  uint8_t reg_addr[2] = {(uint8_t)(reg >> 8), (uint8_t)(reg & 0xFF)};
  uint8_t data[4] = {0};

  if (this->write_read(reg_addr, 2, data, 4) != i2c::ERROR_OK) {
    ESP_LOGW(TAG, "Failed to read register 0x%04X", reg);
    return false;
  }

  *value = ((uint32_t)data[0] << 24) |
           ((uint32_t)data[1] << 16) |
           ((uint32_t)data[2] << 8) |
           data[3];

  ESP_LOGVV(TAG, "Read register 0x%04X = 0x%08X", reg, (unsigned)*value);
  return true;
}

bool AW9310XComponent::write_register(uint16_t reg, uint32_t value) {
  uint8_t data[6];
  data[0] = (uint8_t)(reg >> 8);
  data[1] = (uint8_t)(reg & 0xFF);
  data[2] = (uint8_t)(value >> 24);
  data[3] = (uint8_t)(value >> 16);
  data[4] = (uint8_t)(value >> 8);
  data[5] = (uint8_t)(value & 0xFF);

  if (this->write(data, 6) != i2c::ERROR_OK) {
    ESP_LOGW(TAG, "Failed to write register 0x%04X", reg);
    return false;
  }

  ESP_LOGVV(TAG, "Write register 0x%04X = 0x%08X", reg, (unsigned)value);
  return true;
}

// ВНИМАНИЕ: семантика mask ИНВЕРТИРОВАНА относительно типичной read-modify-write.
// mask содержит 1 в битах, которые НУЖНО СОХРАНИТЬ, и 0 в битах, которые
// будут заменены на value. Так сделано в официальном aw9310x_i2c_write_bits().
// Пример: mask = ~(0x3f << 8) сохраняет всё, кроме битов 8..13.
bool AW9310XComponent::write_register_bits(uint16_t reg, uint32_t mask, uint32_t value) {
  uint32_t reg_val = 0;
  if (!this->read_register(reg, &reg_val)) {
    ESP_LOGE(TAG, "write_bits: read failed, reg=0x%04X", reg);
    return false;
  }
  reg_val &= mask;
  reg_val |= (value & (~mask));
  return this->write_register(reg, reg_val);
}

bool AW9310XComponent::read_chip_id() {
  uint32_t data = 0;
  for (int i = 0; i < 5; i++) {
    if (this->read_register(REG_CHIP_ID, &data)) {
      uint16_t chip_id = (uint16_t)(data >> 16);
      if (chip_id == AW9310X_CHIP_ID) {
        ESP_LOGI(TAG, "Chip ID: 0x%04X", chip_id);
        return true;
      }
      ESP_LOGW(TAG, "Invalid chip ID: 0x%04X (expected: 0x%04X)", chip_id, AW9310X_CHIP_ID);
    }
    delay(10);
  }
  ESP_LOGE(TAG, "Failed to read valid chip ID");
  return false;
}

bool AW9310XComponent::sw_reset() {
  // Официальный aw9310x_sw_reset(): пишет 0 в REG_HOSTCTRL2 и ждёт 20 мс.
  if (!this->write_register(REG_HOSTCTRL2, 0x00000000)) {
    ESP_LOGE(TAG, "Failed to write reset register");
    return false;
  }
  delay(20);
  return true;
}

bool AW9310XComponent::param_load_defaults() {
  const size_t count = sizeof(aw9310x_reg_default) / sizeof(aw9310x_reg_default[0]);
  for (size_t i = 0; i < count; i++) {
    if (!this->write_register(aw9310x_reg_default[i].addr, aw9310x_reg_default[i].data)) {
      ESP_LOGE(TAG, "Default param write failed: addr=0x%04X data=0x%08X",
               aw9310x_reg_default[i].addr, (unsigned)aw9310x_reg_default[i].data);
      return false;
    }
  }
  ESP_LOGI(TAG, "Default parameters loaded (%u regs)", (unsigned)count);
  return true;
}

bool AW9310XComponent::auto_cali() {
  // Официальный aw9310x_auto_cali() (aw9310x.c):
  //   read SCANCTRL0
  //   write_bits(SCANCTRL0, ~(0x3f << 8), (data_en & 0x3f) << 8)
  //   return AW_OK  — БЕЗ ожидания какого-либо бита в HOSTIRQSRC.
  uint32_t data_en = 0;
  if (!this->read_register(REG_SCANCTRL0, &data_en)) {
    ESP_LOGE(TAG, "auto_cali: failed to read SCANCTRL0");
    return false;
  }

  const uint32_t mask  = ~(0x3fUL << 8);
  const uint32_t value = (data_en & 0x3fUL) << 8;
  uint32_t reg_val = (data_en & mask) | (value & ~mask);

  if (!this->write_register(REG_SCANCTRL0, reg_val)) {
    ESP_LOGE(TAG, "auto_cali: failed to write SCANCTRL0");
    return false;
  }
  ESP_LOGI(TAG, "Auto calibration command sent (SCANCTRL0=0x%08X)", (unsigned)reg_val);
  return true;
}

void AW9310XComponent::operation_mode_set(uint8_t mode) {
  if (mode == AW9310X_ACTIVE_MODE && this->old_mode_ != AW9310X_ACTIVE_MODE) {
    if (this->old_mode_ == AW9310X_DEEPSLEEP_MODE) {
      this->write_register(REG_HOSTCTRL1, 1);
    }
    this->write_register(REG_CMD, AW9310X_ACTIVE_MODE);
  } else if (mode == AW9310X_SLEEP_MODE && this->old_mode_ != AW9310X_SLEEP_MODE) {
    if (this->old_mode_ == AW9310X_DEEPSLEEP_MODE) {
      this->write_register(REG_HOSTCTRL1, 1);
    }
    this->write_register(REG_CMD, AW9310X_SLEEP_MODE);
  } else if (mode == AW9310X_DEEPSLEEP_MODE && this->old_mode_ != AW9310X_DEEPSLEEP_MODE) {
    this->write_register(REG_CMD, AW9310X_DEEPSLEEP_MODE);
  } else {
    ESP_LOGW(TAG, "operation_mode_set: no change (mode=%d, old=%d)", mode, this->old_mode_);
    return;
  }
  this->mode_ = mode;
  this->old_mode_ = this->mode_;
  ESP_LOGI(TAG, "Operation mode set to %d", mode);
}

void AW9310XComponent::set_threshold_values() {
  uint16_t th_regs[] = {
    REG_PROXTH0_CH0, REG_PROXTH0_CH1, REG_PROXTH0_CH2,
    REG_PROXTH0_CH3, REG_PROXTH0_CH4
  };
  for (auto ch : this->enabled_channels_) {
    if (ch >= AW9310X_CHANNEL_MAX) continue;
    if (!this->write_register(th_regs[ch], (uint32_t)this->threshold_)) {
      ESP_LOGW(TAG, "Failed to set threshold for channel %d", ch);
    } else {
      ESP_LOGI(TAG, "Set threshold %" PRId32 " for channel %d", this->threshold_, ch);
    }
  }
}

bool AW9310XComponent::read_diff(int32_t *diff) {
  uint16_t diff_regs[] = {
    REG_DIFF_CH0, REG_DIFF_CH1, REG_DIFF_CH2, REG_DIFF_CH3, REG_DIFF_CH4
  };
  for (uint8_t i = 0; i < AW9310X_CHANNEL_MAX; i++) {
    uint32_t value = 0;
    if (!this->read_register(diff_regs[i], &value)) {
      ESP_LOGW(TAG, "Failed to read diff register for channel %d", i);
      return false;
    }
    int32_t d = (int32_t)value;

    // Валидация: официальный AWINIC ограничивает diff диапазоном
    // AW9310X_DIFF_PROX_MIN..AW9310X_DIFF_PROX_MAX (0..1000000).
    // Однако DIFF_CHx — ЗНАКОВОЕ значение, и отрицательный diff нормален
    // (палец удалился / идёт рекалибровка). Поэтому проверяем только
    // верхнюю границу и «мусорные» значения (0x41414141 = "AAAA").
    if (d == 0x41414141 || d > DIFF_PROX_MAX) {
      ESP_LOGW(TAG, "diff[%u] out of range: raw=0x%08X signed=%" PRId32
                    " (I2C error?)", i, (unsigned)value, d);
      return false;  // не обновляем состояние по мусору
    }
    diff[i] = d;
    ESP_LOGV(TAG, "diff[%d] raw=0x%08X signed=%" PRId32 " scaled=%" PRId32,
             i, (unsigned)value, diff[i], diff[i] >> 10);
  }
  return true;
}

void AW9310XComponent::update_touch_states(int32_t *diff) {
  const int32_t on_th  = this->threshold_;
  const int32_t off_th = (int32_t)(this->threshold_ * RELEASE_FACTOR);

  for (auto ch : this->enabled_channels_) {
    if (ch >= AW9310X_CHANNEL_MAX || this->touch_sensors_[ch] == nullptr) continue;

    // Гистерезис:
    //   currently touched  -> отпускаем только если diff < off_th
    //   currently released -> касаемся только если diff > on_th
    bool want_state;
    if (this->channel_states_[ch]) {
      want_state = (diff[ch] >= off_th);
    } else {
      want_state = (diff[ch] > on_th);
    }

    // Дебаунс: состояние меняется только если want_state стабильно N циклов.
    if (want_state == this->channel_states_[ch]) {
      // Состояние не меняется — сбрасываем ожидание
      this->channel_debounce_[ch] = 0;
      this->channel_pending_[ch] = false;
      continue;
    }

    if (this->channel_pending_[ch] && this->channel_pending_state_[ch] == want_state) {
      // Ожидание продолжается — инкрементируем счётчик
      if (++this->channel_debounce_[ch] >= DEBOUNCE_COUNT) {
        this->channel_states_[ch] = want_state;
        this->channel_debounce_[ch] = 0;
        this->channel_pending_[ch] = false;
        this->touch_sensors_[ch]->publish_state(want_state);
        ESP_LOGD(TAG, "Channel %d %s (diff=%" PRId32 ")",
                 ch, want_state ? "touched" : "released", diff[ch]);
      }
    } else {
      // Новое ожидание (или направление изменилось)
      this->channel_pending_[ch] = true;
      this->channel_pending_state_[ch] = want_state;
      this->channel_debounce_[ch] = 1;
    }
  }
}

void AW9310XComponent::register_channel(AW9310XChannel *sensor, uint8_t channel) {
  if (channel >= AW9310X_CHANNEL_MAX) {
    ESP_LOGW(TAG, "Invalid channel %d (max: %d)", channel, AW9310X_CHANNEL_MAX - 1);
    return;
  }
  if (this->touch_sensors_[channel] != nullptr) {
    ESP_LOGW(TAG, "Channel %d already registered", channel);
    return;
  }
  this->touch_sensors_[channel] = static_cast<binary_sensor::BinarySensor*>(sensor);
  this->enabled_channels_.push_back(channel);
  ESP_LOGI(TAG, "Registered channel %d", channel);
}

}  // namespace aw9310x
}  // namespace esphome

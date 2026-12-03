#pragma once

#include "esphome/core/component.h"
#include "esphome/components/binary_sensor/binary_sensor.h"
#include "esphome/components/i2c/i2c.h"
#include "esphome/core/gpio.h"
#include <vector>

namespace esphome {
namespace aw9310x {

class AW9310XChannel;

class AW9310XComponent : public Component, public i2c::I2CDevice {
 public:
  void setup() override;
  void dump_config() override;
  void loop() override;

  void set_interrupt_pin(InternalGPIOPin *pin) { interrupt_pin_ = pin; }
  void set_threshold(int32_t threshold) { threshold_ = threshold; }

  void set_enabled_channels(const std::vector<uint8_t> &channels) {
    enabled_channels_ = channels;
  }

  void register_channel(AW9310XChannel *sensor, uint8_t channel);

  // Бинарные сенсоры касаний. Чип имеет 5 каналов: CS0..CS4.
  binary_sensor::BinarySensor *touch_sensors_[5] = {nullptr};

 protected:
  bool read_register(uint16_t reg, uint32_t *value);
  bool write_register(uint16_t reg, uint32_t value);

  // ВНИМАНИЕ: семантика mask ИНВЕРТИРОВАНА относительно типичной read-modify-write.
  // mask содержит 1 в битах, которые НУЖНО СОХРАНИТЬ, и 0 в битах, которые
  // будут заменены на value. Так сделано в официальном aw9310x_i2c_write_bits().
  // Пример: mask = ~(0x3f << 8) сохраняет всё, кроме битов 8..13.
  bool write_register_bits(uint16_t reg, uint32_t mask, uint32_t value);

  bool read_chip_id();
  bool sw_reset();
  bool param_load_defaults();
  bool auto_cali();
  void operation_mode_set(uint8_t mode);

  void set_threshold_values();
  bool read_diff(int32_t *diff);
  void update_touch_states(int32_t *diff);

 private:
  InternalGPIOPin *interrupt_pin_{nullptr};
  // Официальный дефолт AWINIC: PROXTH0_CH_0_1_2_EN = 100000
  int32_t threshold_{100000};

  std::vector<uint8_t> enabled_channels_;
  bool channel_states_[5] = {false};

  static constexpr uint8_t MAX_CHANNELS = 5;

  // ---- Гистерезис и дебаунс ----
  // Порог отпускания = threshold_ * RELEASE_FACTOR.
  // Если threshold_ = 100000, RELEASE_FACTOR = 0.3f -> отпускание при diff < 30000.
  // Это устраняет дребезг, когда diff колеблется около порога.
  static constexpr float RELEASE_FACTOR = 0.3f;

  // Состояние меняется только если новое состояние стабильно N циклов подряд.
  // При polling 20 мс -> 3 * 20 = 60 мс стабильности.
  // При INTN (быстрые прерывания) можно уменьшить до 2.
  static constexpr uint8_t DEBOUNCE_COUNT = 3;

  uint8_t channel_debounce_[5] = {0};        // счётчик стабильных циклов
  bool channel_pending_[5] = {false};        // есть ли ожидающее изменение
  bool channel_pending_state_[5] = {false};  // какое состояние ожидается

  // INTN — open-drain, активный низкий уровень. Idle = high.
  bool last_interrupt_state_{true};

  uint8_t mode_{0};
  uint8_t old_mode_{0};
};

class AW9310XChannel : public binary_sensor::BinarySensor {
 public:
  void set_channel(uint8_t channel) { channel_ = channel; }
  uint8_t get_channel() const { return channel_; }

 private:
  uint8_t channel_{0};
};

}  // namespace aw9310x
}  // namespace esphome

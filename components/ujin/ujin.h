#pragma once

#include "esphome/core/component.h"
#include "esphome/components/uart/uart.h"
#include "esphome/components/binary_sensor/binary_sensor.h"
#include "esphome/components/light/light_output.h"
#include "esphome/components/switch/switch.h"
#include "esphome/components/number/number.h"
#include "esphome/components/select/select.h"
#include "esphome/components/button/button.h"
#include "esphome/components/text_sensor/text_sensor.h"
#include <vector>
#include <string>
#include <algorithm>

namespace esphome {
namespace ujin {

class UjinComponent;

struct DeviceState {
    uint8_t channel1_brightness = 0;
    uint8_t channel2_brightness = 0;
    bool channel1_on = false;
    bool channel2_on = false;
    bool dimmer1_enabled = true;
    bool dimmer2_enabled = true;
    bool power_phase_only = false;
    uint8_t operation_mode = 0;
    uint8_t dimming_mode = 0;
    uint8_t touch_sensitivity = 1;
    uint16_t timer1 = 0;
    uint16_t timer2 = 0;
    uint16_t min_brightness1 = 0;
    uint16_t max_brightness1 = 10000;
    uint16_t min_brightness2 = 0;
    uint16_t max_brightness2 = 10000;
    uint8_t external_input = 0x18;
    bool buzzer_enabled = true;
};

// ============ UjinLight ============
class UjinLight : public Component, public light::LightOutput {
public:
    void set_ujin_parent(UjinComponent *parent) { parent_ = parent; }
    void set_channel(uint8_t channel) { channel_ = channel; }

    light::LightTraits get_traits() override {
        auto traits = light::LightTraits();
        traits.set_supported_color_modes({light::ColorMode::BRIGHTNESS});
        return traits;
    }

    void write_state(light::LightState *state) override;
    void setup() override;

protected:
    UjinComponent *parent_{nullptr};
    uint8_t channel_{1};
};

// ============ UjinBinarySensor ============
class UjinBinarySensor : public binary_sensor::BinarySensor, public Component {
public:
    void set_ujin_parent(UjinComponent *parent) { parent_ = parent; }
    void set_input_type(uint8_t type) { input_type_ = type; }
    void set_input_number(uint8_t number) { input_number_ = number; }

    void setup() override;
    void loop() override {}

protected:
    UjinComponent *parent_{nullptr};
    uint8_t input_type_{0};
    uint8_t input_number_{1};
};

// ============ UjinSwitch ============
class UjinSwitch : public switch_::Switch, public Component {
public:
    void set_ujin_parent(UjinComponent *parent) { parent_ = parent; }
    void set_switch_type(uint8_t type) { switch_type_ = type; }

    void write_state(bool state) override;
    void setup() override;

protected:
    UjinComponent *parent_{nullptr};
    uint8_t switch_type_{0};
};

// ============ UjinNumber ============
class UjinNumber : public number::Number, public Component {
public:
    void set_ujin_parent(UjinComponent *parent) { parent_ = parent; }
    void set_setting(uint8_t setting) { setting_ = setting; }

    void control(float value) override;
    void setup() override;

protected:
    UjinComponent *parent_{nullptr};
    uint8_t setting_{0};
};

// ============ UjinSelect ============
class UjinSelect : public select::Select, public Component {
public:
    void set_ujin_parent(UjinComponent *parent) { parent_ = parent; }
    void set_select_type(uint8_t type) { select_type_ = type; }

    void control(const std::string &value) override;
    void setup() override;

protected:
    UjinComponent *parent_{nullptr};
    uint8_t select_type_{0};
};

// ============ UjinButton ============
class UjinButton : public button::Button, public Component {
public:
    void set_ujin_parent(UjinComponent *parent) { parent_ = parent; }
    void set_button_type(uint8_t type) { button_type_ = type; }
    void set_duration(uint8_t duration) { duration_ = duration; }

    void press_action() override;
    void setup() override;

protected:
    UjinComponent *parent_{nullptr};
    uint8_t button_type_{0};
    uint8_t duration_{0xFA};
};

// ============ UjinTextSensor ============
class UjinTextSensor : public text_sensor::TextSensor, public Component {
public:
    void set_ujin_parent(UjinComponent *parent) { parent_ = parent; }
    void set_text_type(uint8_t type) { text_type_ = type; }

    void setup() override;
    void loop() override {}

protected:
    UjinComponent *parent_{nullptr};
    uint8_t text_type_{0};
};

// ============ UjinComponent ============
class UjinComponent : public Component, public uart::UARTDevice {
public:
    void setup() override;
    void loop() override;
    void dump_config() override;

    void set_uart_parent(uart::UARTComponent *uart) { uart_ = uart; }

    void set_channel_brightness(uint8_t channel, uint8_t brightness_percent);
    void set_channel_on(uint8_t channel);
    void set_channel_off(uint8_t channel);
    void toggle_channel(uint8_t channel);
    void set_both_brightness(uint8_t brightness_percent);
    void beep_short();
    void beep_long();
    void beep_custom(uint8_t duration);
    void start_dimming(uint8_t channel);
    void stop_dimming(uint8_t channel);
    void request_config();
    void save_full_config();
    void set_power_mode(bool phase_only);
    void set_timer(uint8_t channel, uint16_t seconds);
    void set_brightness_limits(uint8_t channel, uint16_t min_val, uint16_t max_val);
    void set_dimming_enabled(uint8_t channel, bool enabled);
    void set_operation_mode(uint8_t mode);
    void set_dimming_mode(uint8_t mode);
    void set_touch_sensitivity(uint8_t sensitivity);
    void set_buzzer_enabled(bool enabled);

    const DeviceState &get_state() const { return state_; }
    bool get_external_input_1() const { return state_.external_input == 0x1A || state_.external_input == 0x1E; }
    bool get_external_input_2() const { return state_.external_input == 0x1C || state_.external_input == 0x1E; }
    bool get_any_external_input() const { return state_.external_input != 0x18; }
    bool get_dimmer1_enabled() const { return state_.dimmer1_enabled; }
    bool get_dimmer2_enabled() const { return state_.dimmer2_enabled; }
    bool get_channel1_on() const { return state_.channel1_on; }
    bool get_channel2_on() const { return state_.channel2_on; }
    bool get_power_phase_only() const { return state_.power_phase_only; }
    std::string get_external_input_status() const;
    std::string get_operation_mode_str() const;
    std::string get_dimming_mode_str() const;

   
    void register_external_input_1_sensor(binary_sensor::BinarySensor *sensor) { ext_input1_sensor_ = sensor; }
    void register_external_input_2_sensor(binary_sensor::BinarySensor *sensor) { ext_input2_sensor_ = sensor; }
    void register_any_external_input_sensor(binary_sensor::BinarySensor *sensor) { any_ext_input_sensor_ = sensor; }
    void register_dimmer1_enabled_sensor(binary_sensor::BinarySensor *sensor) { dimmer1_enabled_sensor_ = sensor; }
    void register_dimmer2_enabled_sensor(binary_sensor::BinarySensor *sensor) { dimmer2_enabled_sensor_ = sensor; }
    void register_channel1_on_sensor(binary_sensor::BinarySensor *sensor) { channel1_on_sensor_ = sensor; }
    void register_channel2_on_sensor(binary_sensor::BinarySensor *sensor) { channel2_on_sensor_ = sensor; }
    void register_power_phase_only_sensor(binary_sensor::BinarySensor *sensor) { power_phase_only_sensor_ = sensor; }
    void register_external_input_text_sensor(text_sensor::TextSensor *sensor) { external_input_text_sensor_ = sensor; }
    void register_operation_mode_text_sensor(text_sensor::TextSensor *sensor) { operation_mode_text_sensor_ = sensor; }
    void register_dimming_mode_text_sensor(text_sensor::TextSensor *sensor) { dimming_mode_text_sensor_ = sensor; }

protected:
    uart::UARTComponent *uart_{nullptr};
    DeviceState state_;

    binary_sensor::BinarySensor *ext_input1_sensor_{nullptr};
    binary_sensor::BinarySensor *ext_input2_sensor_{nullptr};
    binary_sensor::BinarySensor *any_ext_input_sensor_{nullptr};
    binary_sensor::BinarySensor *dimmer1_enabled_sensor_{nullptr};
    binary_sensor::BinarySensor *dimmer2_enabled_sensor_{nullptr};
    binary_sensor::BinarySensor *channel1_on_sensor_{nullptr};
    binary_sensor::BinarySensor *channel2_on_sensor_{nullptr};
    binary_sensor::BinarySensor *power_phase_only_sensor_{nullptr};

    text_sensor::TextSensor *external_input_text_sensor_{nullptr};
    text_sensor::TextSensor *operation_mode_text_sensor_{nullptr};
    text_sensor::TextSensor *dimming_mode_text_sensor_{nullptr};

    std::vector<uint8_t> rx_buffer_;
    static constexpr size_t MAX_RX_SIZE = 128;

    uint8_t calculate_crc(const std::vector<uint8_t> &data);
    void send_command(const std::vector<uint8_t> &command);
    void parse_short_response(const std::vector<uint8_t> &data);
    void parse_long_response(const std::vector<uint8_t> &data);
    void parse_debug_log(const std::vector<uint8_t> &data);
    void publish_state();
    void update_sensors();
};

}  // namespace ujin
}  // namespace esphome
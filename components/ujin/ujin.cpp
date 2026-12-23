#include "ujin.h"
#include "esphome/core/log.h"
#include "esphome/core/hal.h"
#include <algorithm>
#include <map>          
#include <cstdio>      

namespace esphome {
namespace ujin {

static const char *const TAG = "ujin";

// ============ UjinComponent ============

void UjinComponent::setup() {
    ESP_LOGCONFIG(TAG, "Setting up Ujin Dimmer Component...");
    rx_buffer_.reserve(MAX_RX_SIZE);
    request_config();
}

uint8_t UjinComponent::calculate_crc(const std::vector<uint8_t> &data) {
    uint8_t crc = 0;
    for (uint8_t byte : data) {
        crc ^= byte;
    }
    return crc;
}

void UjinComponent::send_command(const std::vector<uint8_t> &command) {
    if (uart_ == nullptr) {
        ESP_LOGE(TAG, "UART not initialized!");
        return;
    }

    std::string hex_str;
    for (uint8_t b : command) {
        char hex[3];
        snprintf(hex, sizeof(hex), "%02X", b);
        hex_str += hex;
        hex_str += " ";
    }
    ESP_LOGD(TAG, "Sending: %s", hex_str.c_str());

    uart_->write_array(command.data(), command.size());
}

void UjinComponent::set_channel_brightness(uint8_t channel, uint8_t brightness_percent) {
    if (channel < 1 || channel > 2) return;
    if (brightness_percent > 100) brightness_percent = 100;

    bool dimming_enabled = (channel == 1) ? state_.dimmer1_enabled : state_.dimmer2_enabled;
    uint8_t value;
    if (!dimming_enabled) {
        value = (brightness_percent > 0) ? 0x01 : 0x00;
    } else {
        value = brightness_percent;
    }

    std::vector<uint8_t> message = {0xC8, 0x07};
    uint8_t cmd = (channel == 1) ? 0x30 : 0x32;
    message.push_back(cmd);
    message.push_back(0x02);
    message.push_back(0x00);
    message.push_back(value);

    uint8_t crc = calculate_crc(message);
    message.push_back(crc);

    send_command(message);

    if (channel == 1) {
        state_.channel1_brightness = brightness_percent;
        state_.channel1_on = (brightness_percent > 0);
    } else {
        state_.channel2_brightness = brightness_percent;
        state_.channel2_on = (brightness_percent > 0);
    }

    publish_state();
}

void UjinComponent::set_channel_on(uint8_t channel) {
    set_channel_brightness(channel, 100);
}

void UjinComponent::set_channel_off(uint8_t channel) {
    set_channel_brightness(channel, 0);
}

void UjinComponent::toggle_channel(uint8_t channel) {
    if (channel == 1) {
        set_channel_brightness(1, state_.channel1_on ? 0 : 100);
    } else if (channel == 2) {
        set_channel_brightness(2, state_.channel2_on ? 0 : 100);
    }
}

void UjinComponent::set_both_brightness(uint8_t brightness_percent) {
    if (brightness_percent > 100) brightness_percent = 100;

    bool both_dimming = state_.dimmer1_enabled && state_.dimmer2_enabled;
    uint8_t value;
    if (!both_dimming) {
        value = (brightness_percent > 0) ? 0x01 : 0x00;
    } else {
        value = brightness_percent;
    }

    std::vector<uint8_t> message = {0xC8, 0x07, 0x33, 0x02, 0x00, value};
    uint8_t crc = calculate_crc(message);
    message.push_back(crc);

    send_command(message);

    state_.channel1_brightness = brightness_percent;
    state_.channel2_brightness = brightness_percent;
    state_.channel1_on = (brightness_percent > 0);
    state_.channel2_on = (brightness_percent > 0);

    publish_state();
}

void UjinComponent::beep_short() {
    beep_custom(0xFA);
}

void UjinComponent::beep_long() {
    beep_custom(0xFB);
}

void UjinComponent::beep_custom(uint8_t duration) {
    if (!state_.buzzer_enabled) return;

    std::vector<uint8_t> message = {0xC8, 0x07, 0x0B, 0x02, 0x00, duration};
    uint8_t crc = calculate_crc(message);
    message.push_back(crc);
    send_command(message);
}

void UjinComponent::start_dimming(uint8_t channel) {
    std::vector<uint8_t> message = {0xC8, 0x07};

    if (channel == 1) {
        message.push_back(0x34);
        message.push_back(0x02);
        message.push_back(0x00);
    } else if (channel == 2) {
        message.push_back(0x34);
        message.push_back(0x02);
        message.push_back(0x01);
    } else if (channel == 3) {
        message.push_back(0x36);
        message.push_back(0x02);
        message.push_back(0x00);
    } else {
        return;
    }

    message.push_back(0x64);
    uint8_t crc = calculate_crc(message);
    message.push_back(crc);

    send_command(message);
}

void UjinComponent::stop_dimming(uint8_t channel) {
    std::vector<uint8_t> message = {0xC8, 0x07};

    if (channel == 1) {
        message.push_back(0x35);
        message.push_back(0x02);
        message.push_back(0x00);
    } else if (channel == 2) {
        message.push_back(0x35);
        message.push_back(0x02);
        message.push_back(0x01);
    } else if (channel == 3) {
        message.push_back(0x37);
        message.push_back(0x02);
        message.push_back(0x00);
    } else {
        return;
    }

    message.push_back(0x64);
    uint8_t crc = calculate_crc(message);
    message.push_back(crc);

    send_command(message);
}

void UjinComponent::request_config() {
    std::vector<uint8_t> message = {0xC8, 0x07, 0x50, 0x02, 0x00, 0x00};
    uint8_t crc = calculate_crc(message);
    message.push_back(crc);
    send_command(message);
    ESP_LOGI(TAG, "Requested configuration from device");
}


void UjinComponent::save_full_config() {
    std::vector<uint8_t> message = {
        0xC8, 0x29, 0x66, 0x24,
        static_cast<uint8_t>(state_.power_phase_only ? 0xF0 : 0xF1),
        static_cast<uint8_t>(state_.timer1 >> 8),
        static_cast<uint8_t>(state_.timer1 & 0xFF),
        static_cast<uint8_t>(state_.timer2 >> 8),
        static_cast<uint8_t>(state_.timer2 & 0xFF),
        static_cast<uint8_t>(state_.max_brightness1 >> 8),
        static_cast<uint8_t>(state_.max_brightness1 & 0xFF),
        static_cast<uint8_t>(state_.min_brightness1 >> 8),
        static_cast<uint8_t>(state_.min_brightness1 & 0xFF),
        0x32, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0A, 0x00,
        static_cast<uint8_t>(state_.dimmer1_enabled ? 0xC5 : 0xC4),
        0xFF, 0xCA, 0x08,
        static_cast<uint8_t>(state_.max_brightness2 >> 8),
        static_cast<uint8_t>(state_.max_brightness2 & 0xFF),
        static_cast<uint8_t>(state_.min_brightness2 >> 8),
        static_cast<uint8_t>(state_.min_brightness2 & 0xFF),
        0x32, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0A, 0x00,
        static_cast<uint8_t>(state_.dimmer2_enabled ? 0xC5 : 0xC4),
        0xFF, 0xF4, 0x01, 0x00, 0x00, 0x34, 0x12
    };

    uint8_t crc = calculate_crc(message);
    message.push_back(crc);

    send_command(message);
    ESP_LOGI(TAG, "Full configuration saved");
}

void UjinComponent::set_power_mode(bool phase_only) {
    state_.power_phase_only = phase_only;
    save_full_config();
    publish_state();
}


void UjinComponent::set_timer(uint8_t channel, uint16_t minutes) {
    uint32_t seconds = static_cast<uint32_t>(minutes) * 60;
    if (seconds > 65535) seconds = 65535;  // ограничение PIC16 (18 ч 12 мин)

    if (channel == 1) {
        state_.timer1 = static_cast<uint16_t>(seconds);
    } else if (channel == 2) {
        state_.timer2 = static_cast<uint16_t>(seconds);
    }
    save_full_config();
    publish_state();
}


void UjinComponent::set_brightness_limits(uint8_t channel, uint16_t min_percent, uint16_t max_percent) {
    if (min_percent > 100) min_percent = 100;
    if (max_percent > 100) max_percent = 100;
    if (min_percent > max_percent) std::swap(min_percent, max_percent);

    uint16_t min_val = static_cast<uint16_t>(min_percent * 100);
    uint16_t max_val = static_cast<uint16_t>(max_percent * 100);

    if (channel == 1) {
        state_.min_brightness1 = min_val;
        state_.max_brightness1 = max_val;
    } else {
        state_.min_brightness2 = min_val;
        state_.max_brightness2 = max_val;
    }
    save_full_config();
    publish_state();
}

void UjinComponent::set_dimming_enabled(uint8_t channel, bool enabled) {
    if (channel == 1) {
        state_.dimmer1_enabled = enabled;
    } else if (channel == 2) {
        state_.dimmer2_enabled = enabled;
    } else if (channel == 3) {
        state_.dimmer1_enabled = enabled;
        state_.dimmer2_enabled = enabled;
    }
    save_full_config();
    publish_state();
}

void UjinComponent::set_operation_mode(uint8_t mode) {
    if (mode > 3) mode = 0;
    state_.operation_mode = mode;

    std::vector<uint8_t> message = {0xC8, 0x07, 0x40, 0x02, 0x00, mode};
    uint8_t crc = calculate_crc(message);
    message.push_back(crc);
    send_command(message);

    save_full_config();
    publish_state();
}

void UjinComponent::set_dimming_mode(uint8_t mode) {
    if (mode > 3) mode = 0;
    state_.dimming_mode = mode;

    switch (mode) {
        case 0:
            state_.dimmer1_enabled = true;
            state_.dimmer2_enabled = true;
            break;
        case 1:
            state_.dimmer1_enabled = true;
            state_.dimmer2_enabled = false;
            break;
        case 2:
            state_.dimmer1_enabled = false;
            state_.dimmer2_enabled = true;
            break;
        case 3:
            state_.dimmer1_enabled = false;
            state_.dimmer2_enabled = false;
            break;
    }
    save_full_config();
    publish_state();
}

void UjinComponent::set_touch_sensitivity(uint8_t sensitivity) {
    if (sensitivity > 2) sensitivity = 1;
    state_.touch_sensitivity = sensitivity;

    uint8_t threshold = (sensitivity == 0) ? 0x64 : (sensitivity == 1) ? 0xC8 : 0xFF;
    std::vector<uint8_t> message = {0xC8, 0x07, 0x41, 0x02, 0x00, threshold};
    uint8_t crc = calculate_crc(message);
    message.push_back(crc);
    send_command(message);

    save_full_config();
    publish_state();
}

void UjinComponent::set_buzzer_enabled(bool enabled) {
    state_.buzzer_enabled = enabled;
    publish_state();
}

std::string UjinComponent::get_external_input_status() const {
    switch (state_.external_input) {
        case 0x18: return "Ничего";
        case 0x1A: return "Вход 1";
        case 0x1C: return "Вход 2";
        case 0x1E: return "Оба входа";
        default: return "Неизвестно";
    }
}

std::string UjinComponent::get_operation_mode_str() const {
    switch (state_.operation_mode) {
        case 0: return "Двойной";
        case 1: return "Одиночный";
        case 2: return "Локальный-удаленный";
        case 3: return "Удаленный-локальный";
        default: return "Неизвестно";
    }
}

std::string UjinComponent::get_dimming_mode_str() const {
    switch (state_.dimming_mode) {
        case 0: return "Оба канала";
        case 1: return "Только канал 1";
        case 2: return "Только канал 2";
        case 3: return "Отключено";
        default: return "Неизвестно";
    }
}

void UjinComponent::publish_state() {
    update_sensors();
}

void UjinComponent::update_sensors() {
    if (ext_input1_sensor_) ext_input1_sensor_->publish_state(get_external_input_1());
    if (ext_input2_sensor_) ext_input2_sensor_->publish_state(get_external_input_2());
    if (any_ext_input_sensor_) any_ext_input_sensor_->publish_state(get_any_external_input());
    if (dimmer1_enabled_sensor_) dimmer1_enabled_sensor_->publish_state(get_dimmer1_enabled());
    if (dimmer2_enabled_sensor_) dimmer2_enabled_sensor_->publish_state(get_dimmer2_enabled());
    if (channel1_on_sensor_) channel1_on_sensor_->publish_state(get_channel1_on());
    if (channel2_on_sensor_) channel2_on_sensor_->publish_state(get_channel2_on());
    if (power_phase_only_sensor_) power_phase_only_sensor_->publish_state(get_power_phase_only());

    if (external_input_text_sensor_) external_input_text_sensor_->publish_state(get_external_input_status());
    if (operation_mode_text_sensor_) operation_mode_text_sensor_->publish_state(get_operation_mode_str());
    if (dimming_mode_text_sensor_) dimming_mode_text_sensor_->publish_state(get_dimming_mode_str());
}


void UjinComponent::loop() {
    if (uart_ == nullptr) return;

    while (uart_->available()) {
        uint8_t byte;
        if (uart_->read_byte(&byte)) {
            rx_buffer_.push_back(byte);

            // Защита от мусора
            if (rx_buffer_.size() > 1 && rx_buffer_[0] != 0xC8 && rx_buffer_[0] != 0x02) {
                rx_buffer_.clear();
                continue;
            }

            // ---- Длинный ответ конфигурации: 02:4A/4D:66:24:... (41 байт) ----
            if (rx_buffer_[0] == 0x02 && rx_buffer_.size() >= 3 && rx_buffer_[2] == 0x66) {
                if (rx_buffer_.size() == 41) {
                    parse_long_response(rx_buffer_);
                    rx_buffer_.clear();
                } else if (rx_buffer_.size() > 60) {
                    rx_buffer_.clear();
                }
                continue;
            }

            // ---- Короткий debug-лог от PIC16: 02:... (10+ байт, не 41) ----
            if (rx_buffer_[0] == 0x02 && rx_buffer_.size() >= 10 && rx_buffer_.size() < 41) {
                parse_debug_log(rx_buffer_);
                rx_buffer_.clear();
                continue;
            }

            // ---- Короткий ответ: C8 07 ... (7 байт) ----
            if (rx_buffer_[0] == 0xC8 && rx_buffer_.size() >= 7) {
                std::vector<uint8_t> data(rx_buffer_.begin(), rx_buffer_.end() - 1);
                uint8_t received_crc = rx_buffer_.back();
                uint8_t calc_crc = calculate_crc(data);

                if (calc_crc == received_crc) {
                    parse_short_response(rx_buffer_);
                    rx_buffer_.clear();
                } else if (rx_buffer_.size() > MAX_RX_SIZE) {
                    rx_buffer_.clear();
                }
                continue;
            }

            if (rx_buffer_.size() > MAX_RX_SIZE) {
                rx_buffer_.clear();
            }
        }
    }
}

void UjinComponent::parse_short_response(const std::vector<uint8_t> &data) {
    if (data.size() < 7) return;

    ESP_LOGD(TAG, "Short response: %02X %02X %02X %02X %02X %02X %02X",
             data[0], data[1], data[2], data[3], data[4], data[5], data[6]);

    uint8_t cmd = data[2];
    uint8_t arg = data[5];

    if (cmd == 0x30) {
        state_.channel1_brightness = arg;
        state_.channel1_on = (arg > 0);
        publish_state();
    } else if (cmd == 0x32) {
        state_.channel2_brightness = arg;
        state_.channel2_on = (arg > 0);
        publish_state();
    } else if (cmd == 0x33) {
        state_.channel1_brightness = arg;
        state_.channel2_brightness = arg;
        state_.channel1_on = (arg > 0);
        state_.channel2_on = (arg > 0);
        publish_state();
    }
}


void UjinComponent::parse_long_response(const std::vector<uint8_t> &data) {
    ESP_LOGD(TAG, "Long response (%d bytes)", data.size());

    if (data.size() < 41) return;

    state_.power_phase_only = (data[4] == 0xF0);
    state_.timer1 = (data[5] << 8) | data[6];
    state_.timer2 = (data[7] << 8) | data[8];
    state_.max_brightness1 = (data[9] << 8) | data[10];
    state_.min_brightness1 = (data[11] << 8) | data[12];
    state_.max_brightness2 = (data[13] << 8) | data[14];
    state_.min_brightness2 = (data[15] << 8) | data[16];
    state_.dimmer1_enabled = (data[18] == 0xC5);
    state_.dimmer2_enabled = (data[32] == 0xC5);

    for (size_t i = 10; i < std::min<size_t>(data.size(), 20); i++) {
        if (data[i] >= 0x18 && data[i] <= 0x1E) {
            state_.external_input = data[i];
            break;
        }
    }

    publish_state();
}


void UjinComponent::parse_debug_log(const std::vector<uint8_t> &data) {
    if (data.size() < 10) return;

    std::string hex;
    for (uint8_t b : data) {
        char buf[4];
        snprintf(buf, sizeof(buf), "%02X ", b);
        hex += buf;
    }
    ESP_LOGD(TAG, "Debug log from PIC16: %s", hex.c_str());

    for (size_t i = 10; i < std::min<size_t>(data.size(), 17); i++) {
        if (data[i] >= 0x18 && data[i] <= 0x1E) {
            state_.external_input = data[i];
            publish_state();
            break;
        }
    }
}

void UjinComponent::dump_config() {
    ESP_LOGCONFIG(TAG, "Ujin Dimmer Component:");
    ESP_LOGCONFIG(TAG, "  Channel 1: %s, Brightness: %d%%",
                  state_.channel1_on ? "ON" : "OFF", state_.channel1_brightness);
    ESP_LOGCONFIG(TAG, "  Channel 2: %s, Brightness: %d%%",
                  state_.channel2_on ? "ON" : "OFF", state_.channel2_brightness);
    ESP_LOGCONFIG(TAG, "  Dimming: CH1=%s, CH2=%s",
                  state_.dimmer1_enabled ? "enabled" : "disabled",
                  state_.dimmer2_enabled ? "enabled" : "disabled");
    ESP_LOGCONFIG(TAG, "  External input: 0x%02X", state_.external_input);
    ESP_LOGCONFIG(TAG, "  Buzzer: %s", state_.buzzer_enabled ? "enabled" : "disabled");
}

// ============ UjinLight ============

void UjinLight::setup() {
    ESP_LOGD(TAG, "Setting up UjinLight channel %d", channel_);
}

void UjinLight::write_state(light::LightState *state) {
    if (parent_ == nullptr) return;

    float brightness;
    state->current_values_as_brightness(&brightness);
    uint8_t percent = (uint8_t)(brightness * 100.0f);

    parent_->set_channel_brightness(channel_, percent);
}

// ============ UjinBinarySensor ============

void UjinBinarySensor::setup() {
    ESP_LOGD(TAG, "Setting up UjinBinarySensor type %d", input_type_);
}

// ============ UjinSwitch ============

void UjinSwitch::setup() {
    ESP_LOGD(TAG, "Setting up UjinSwitch type %d", switch_type_);
}

void UjinSwitch::write_state(bool state) {
    if (parent_ == nullptr) return;

    if (switch_type_ == 0) {
        parent_->set_buzzer_enabled(state);
    } else if (switch_type_ == 1) {
        parent_->set_dimming_enabled(1, state);
    } else if (switch_type_ == 2) {
        parent_->set_dimming_enabled(2, state);
    }
    this->publish_state(state);
}

// ============ UjinNumber ============

void UjinNumber::setup() {
    ESP_LOGD(TAG, "Setting up UjinNumber setting %d", setting_);
}


void UjinNumber::control(float value) {
    if (parent_ == nullptr) return;

    if (setting_ == 0) {          // timer1 (минуты)
        parent_->set_timer(1, static_cast<uint16_t>(value));
    } else if (setting_ == 1) {   // timer2 (минуты)
        parent_->set_timer(2, static_cast<uint16_t>(value));
    } else if (setting_ == 2) {   // min_brightness1 (проценты)
        parent_->set_brightness_limits(1, static_cast<uint16_t>(value),
                                       parent_->get_state().max_brightness1 / 100);
    } else if (setting_ == 3) {   // max_brightness1 (проценты)
        parent_->set_brightness_limits(1,
                                       parent_->get_state().min_brightness1 / 100,
                                       static_cast<uint16_t>(value));
    } else if (setting_ == 4) {   // min_brightness2 (проценты)
        parent_->set_brightness_limits(2, static_cast<uint16_t>(value),
                                       parent_->get_state().max_brightness2 / 100);
    } else if (setting_ == 5) {   // max_brightness2 (проценты)
        parent_->set_brightness_limits(2,
                                       parent_->get_state().min_brightness2 / 100,
                                       static_cast<uint16_t>(value));
    }
    this->publish_state(value);
}

// ============ UjinSelect ============

void UjinSelect::setup() {
    ESP_LOGD(TAG, "Setting up UjinSelect type %d", select_type_);
    // Опции уже установлены через select.new_select(config, options=...)
}

void UjinSelect::control(const std::string &value) {
    if (parent_ == nullptr) return;

    if (select_type_ == 0) {
        std::map<std::string, uint8_t> modes = {
            {"Двойной", 0}, {"Одиночный", 1},
            {"Локальный-удаленный", 2}, {"Удаленный-локальный", 3}
        };
        auto it = modes.find(value);
        if (it != modes.end()) {
            parent_->set_operation_mode(it->second);
        }
    } else if (select_type_ == 1) {
        std::map<std::string, uint8_t> modes = {
            {"Оба канала", 0}, {"Только канал 1", 1},
            {"Только канал 2", 2}, {"Отключено", 3}
        };
        auto it = modes.find(value);
        if (it != modes.end()) {
            parent_->set_dimming_mode(it->second);
        }
    } else if (select_type_ == 2) {
        std::map<std::string, uint8_t> modes = {
            {"Низкая", 0}, {"Средняя", 1}, {"Высокая", 2}
        };
        auto it = modes.find(value);
        if (it != modes.end()) {
            parent_->set_touch_sensitivity(it->second);
        }
    }
    this->publish_state(value);
}

// ============ UjinButton ============

void UjinButton::setup() {
    ESP_LOGD(TAG, "Setting up UjinButton type %d", button_type_);
}

void UjinButton::press_action() {
    if (parent_ == nullptr) return;

    if (button_type_ == 0) {
        parent_->beep_short();
    } else if (button_type_ == 1) {
        parent_->beep_long();
    } else if (button_type_ == 2) {
        parent_->beep_custom(duration_);
    } else if (button_type_ == 3) {
        parent_->save_full_config();
    } else if (button_type_ == 4) {
        parent_->request_config();
    }
}

// ============ UjinTextSensor ============

void UjinTextSensor::setup() {
    ESP_LOGD(TAG, "Setting up UjinTextSensor type %d", text_type_);
}

}  // namespace ujin
}  // namespace esphome
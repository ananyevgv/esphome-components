#include "leak_ble.h"
#include "esphome/core/log.h"

namespace esphome {
namespace leak_ble {

static const char *const TAG = "leak_ble";

void LeakBLE::dump_config() {
  ESP_LOGCONFIG(TAG, "Leak BLE:");
  ESP_LOGCONFIG(TAG, "  MAC: %012llX", this->address_);
  ESP_LOGCONFIG(TAG, "  Manufacturer ID: 0x%04X", this->manufacturer_id_);
}

bool LeakBLE::parse_device(const esp32_ble_tracker::ESPBTDevice &device) {
  ESP_LOGV(TAG, "BLE device: %s rssi=%d", device.address_str().c_str(), device.get_rssi());

  if (device.address_uint64() != this->address_)
    return false;

  ESP_LOGD(TAG, "MAC match: %s", device.address_str().c_str());
  ESP_LOGD(TAG, "  manufacturer_datas: %u", device.get_manufacturer_datas().size());

  for (auto &manu : device.get_manufacturer_datas()) {
    // Проверка manufacturer_id (UUID16)
    if (manu.uuid.type() != esp32_ble_tracker::ESPBTUUID::Type::UUID16)
      continue;
    if (manu.uuid.uuid16() != this->manufacturer_id_)
      continue;

    // payload: [initial_hi, initial_lo, battery, status, counter]
    if (manu.data.size() < 5)
      continue;

    const uint8_t *d = manu.data.data();
    uint8_t battery = d[2];   // 0x50 = 80%
    uint8_t status  = d[3];   // 0x04

    ESP_LOGD(TAG, "Leak %012llX: battery=%u%% status=0x%02X counter=%u",
             this->address_, battery, status, d[4]);

    if (this->battery_sensor_)
      this->battery_sensor_->publish_state(battery);
    if (this->status_sensor_)
      this->status_sensor_->publish_state(status);

    // Битовые флаги
    if (this->leak_sensor_)
      this->leak_sensor_->publish_state((status >> 1) & 0x01);
    if (this->input_sensor_)
      this->input_sensor_->publish_state((status >> 2) & 0x01);
    if (this->press_sensor_)
      this->press_sensor_->publish_state((status >> 0) & 0x01);
    if (this->long_press_sensor_)
      this->long_press_sensor_->publish_state((status >> 5) & 0x01);
    if (this->very_long_press_sensor_)
      this->very_long_press_sensor_->publish_state((status >> 6) & 0x01);

    // Текст
    if (this->status_text_) {
      const char *txt = "UNKNOWN";
      if (status == 2 || status == 4 || status == 6) txt = "LEAK";
      else if (status == 0) txt = "OK";
      this->status_text_->publish_state(txt);
    }

    return true;
  }
  return false;
}

}  // namespace leak_ble
}  // namespace esphome
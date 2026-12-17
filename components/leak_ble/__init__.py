import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import esp32_ble_tracker
from esphome.const import CONF_ID, CONF_MAC_ADDRESS

DEPENDENCIES = ["esp32_ble_tracker"]
AUTO_LOAD = ["sensor", "binary_sensor", "text_sensor"]

leak_ble_ns = cg.esphome_ns.namespace("leak_ble")
LeakBLE = leak_ble_ns.class_("LeakBLE", cg.Component, esp32_ble_tracker.ESPBTDeviceListener)

CONF_LEAK_BLE_ID = "leak_ble_id"
CONF_MANUFACTURER_ID = "manufacturer_id"

CONFIG_SCHEMA = cv.ensure_list(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(LeakBLE),
            cv.Required(CONF_MAC_ADDRESS): cv.mac_address,
            cv.Optional(CONF_MANUFACTURER_ID, default=0xFFFF): cv.uint16_t,
        }
    ).extend(cv.COMPONENT_SCHEMA).extend(esp32_ble_tracker.ESP_BLE_DEVICE_SCHEMA)
)


async def to_code(config):
    for conf in config:
        var = cg.new_Pvariable(conf[CONF_ID])
        await cg.register_component(var, conf)
        await esp32_ble_tracker.register_ble_device(var, conf)
        cg.add(var.set_address(conf[CONF_MAC_ADDRESS].as_hex))
        cg.add(var.set_manufacturer_id(conf[CONF_MANUFACTURER_ID]))
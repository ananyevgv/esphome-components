import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import text_sensor

from . import leak_ble_ns, LeakBLE, CONF_LEAK_BLE_ID

DEPENDENCIES = ["leak_ble"]

CONF_STATUS = "status"

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_LEAK_BLE_ID): cv.use_id(LeakBLE),
        cv.Optional(CONF_STATUS): text_sensor.text_sensor_schema(),
    }
)


async def to_code(config):
    parent = await cg.get_variable(config[CONF_LEAK_BLE_ID])
    if CONF_STATUS in config:
        t = await text_sensor.new_text_sensor(config[CONF_STATUS])
        cg.add(parent.set_status_text(t))
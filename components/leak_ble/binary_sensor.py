import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import binary_sensor
from esphome.const import CONF_ID

from . import leak_ble_ns, LeakBLE, CONF_LEAK_BLE_ID

DEPENDENCIES = ["leak_ble"]

CONF_LEAK = "leak"
CONF_INPUT = "input"
CONF_PRESS = "press"
CONF_LONG_PRESS = "long_press"
CONF_VERY_LONG_PRESS = "very_long_press"

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_LEAK_BLE_ID): cv.use_id(LeakBLE),
        cv.Optional(CONF_LEAK): binary_sensor.binary_sensor_schema(
            device_class="moisture",
        ),
        cv.Optional(CONF_INPUT): binary_sensor.binary_sensor_schema(),
        cv.Optional(CONF_PRESS): binary_sensor.binary_sensor_schema(),
        cv.Optional(CONF_LONG_PRESS): binary_sensor.binary_sensor_schema(),
        cv.Optional(CONF_VERY_LONG_PRESS): binary_sensor.binary_sensor_schema(),
    }
)


async def to_code(config):
    parent = await cg.get_variable(config[CONF_LEAK_BLE_ID])
    if CONF_LEAK in config:
        b = await binary_sensor.new_binary_sensor(config[CONF_LEAK])
        cg.add(parent.set_leak_sensor(b))
    if CONF_INPUT in config:
        b = await binary_sensor.new_binary_sensor(config[CONF_INPUT])
        cg.add(parent.set_input_sensor(b))
    if CONF_PRESS in config:
        b = await binary_sensor.new_binary_sensor(config[CONF_PRESS])
        cg.add(parent.set_press_sensor(b))
    if CONF_LONG_PRESS in config:
        b = await binary_sensor.new_binary_sensor(config[CONF_LONG_PRESS])
        cg.add(parent.set_long_press_sensor(b))
    if CONF_VERY_LONG_PRESS in config:
        b = await binary_sensor.new_binary_sensor(config[CONF_VERY_LONG_PRESS])
        cg.add(parent.set_very_long_press_sensor(b))
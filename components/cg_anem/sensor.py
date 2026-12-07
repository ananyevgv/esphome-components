import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import sensor
from esphome.const import (
    CONF_ID,
    UNIT_CELSIUS,
    UNIT_VOLT,
    UNIT_WATT,
    DEVICE_CLASS_TEMPERATURE,
    DEVICE_CLASS_VOLTAGE,
)

from . import cg_anem_ns, CGAnem, CGAnemSensor, CONF_CG_ANEM_ID

DEPENDENCIES = ["cg_anem"]

CONF_AIR_FLOW = "air_flow"
CONF_AMBIENT_TEMPERATURE = "ambient_temperature"
CONF_HOTEND_TEMPERATURE = "hotend_temperature"
CONF_VOLTAGE = "voltage"
CONF_HEAT_POWER = "heat_power"
CONF_MIN_FLOW = "min_flow"
CONF_MAX_FLOW = "max_flow"
CONF_CONSUMPTION = "consumption"

# Имена должны совпадать с enum CGAnemField в cg_anem.h
FIELD_MAP = {
    CONF_AIR_FLOW: "AIR_FLOW",
    CONF_AMBIENT_TEMPERATURE: "AMBIENT_TEMPERATURE",
    CONF_HOTEND_TEMPERATURE: "HOTEND_TEMPERATURE",
    CONF_VOLTAGE: "VOLTAGE",
    CONF_HEAT_POWER: "HEAT_POWER",
    CONF_MIN_FLOW: "MIN_FLOW",
    CONF_MAX_FLOW: "MAX_FLOW",
    CONF_CONSUMPTION: "CONSUMPTION",
}

SENSOR_SCHEMAS = {
    CONF_AIR_FLOW: sensor.sensor_schema(
        unit_of_measurement="m/s", accuracy_decimals=1, icon="mdi:weather-windy"
    ),
    CONF_AMBIENT_TEMPERATURE: sensor.sensor_schema(
        unit_of_measurement=UNIT_CELSIUS,
        accuracy_decimals=1,
        device_class=DEVICE_CLASS_TEMPERATURE,
    ),
    CONF_HOTEND_TEMPERATURE: sensor.sensor_schema(
        unit_of_measurement=UNIT_CELSIUS,
        accuracy_decimals=1,
        device_class=DEVICE_CLASS_TEMPERATURE,
    ),
    CONF_VOLTAGE: sensor.sensor_schema(
        unit_of_measurement=UNIT_VOLT,
        accuracy_decimals=1,
        device_class=DEVICE_CLASS_VOLTAGE,
    ),
    CONF_HEAT_POWER: sensor.sensor_schema(
        unit_of_measurement=UNIT_WATT, accuracy_decimals=1
    ),
    CONF_MIN_FLOW: sensor.sensor_schema(unit_of_measurement="m/s", accuracy_decimals=1),
    CONF_MAX_FLOW: sensor.sensor_schema(unit_of_measurement="m/s", accuracy_decimals=1),
    CONF_CONSUMPTION: sensor.sensor_schema(accuracy_decimals=1),
}

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_CG_ANEM_ID): cv.use_id(CGAnem),
        **{cv.Optional(k): v for k, v in SENSOR_SCHEMAS.items()},
    }
)


async def to_code(config):
    parent = await cg.get_variable(config[CONF_CG_ANEM_ID])
    for key, enum_name in FIELD_MAP.items():
        if key in config:
            conf = config[key]
            field_enum = cg.RawExpression(f"cg_anem::CGAnemField::{enum_name}")
            var = cg.new_Pvariable(conf[CONF_ID], parent, field_enum)
            await sensor.register_sensor(var, conf)
            await cg.register_component(var, conf)
    await cg.register_parented(var, config[CONF_ID])
    templ = await cg.templatable(config["address"], args, cg.uint8)
    cg.add(var.set_address(templ))
    return var

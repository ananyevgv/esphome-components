import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import sensor
from esphome.const import (
    UNIT_CELSIUS,
    UNIT_VOLT,
    UNIT_WATT,
    DEVICE_CLASS_TEMPERATURE,
    DEVICE_CLASS_VOLTAGE,
)

from . import CGAnem, CONF_CG_ANEM_ID

DEPENDENCIES = ["cg_anem"]

CONF_AMBIENT_TEMPERATURE = "ambient_temperature"
CONF_HOTEND_TEMPERATURE = "hotend_temperature"
CONF_TEMPERATURE_DIFFERENCE = "temperature_difference"
CONF_HEAT_POWER = "heat_power"
CONF_AIR_FLOW_RATE = "air_flow_rate"
CONF_AIR_CONSUMPTION = "air_consumption"
CONF_MIN_AIR_FLOW_RATE = "min_air_flow_rate"
CONF_MAX_AIR_FLOW_RATE = "max_air_flow_rate"
CONF_SUPPLY_VOLTAGE = "supply_voltage"
CONF_FIRMWARE_VERSION = "firmware_version"
CONF_DUCT_AREA_SENSOR = "duct_area_sensor"

SENSOR_SCHEMAS = {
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
    CONF_TEMPERATURE_DIFFERENCE: sensor.sensor_schema(
        unit_of_measurement=UNIT_CELSIUS,
        accuracy_decimals=1,
        device_class=DEVICE_CLASS_TEMPERATURE,
    ),
    CONF_HEAT_POWER: sensor.sensor_schema(
        unit_of_measurement=UNIT_WATT,
        accuracy_decimals=1,
    ),
    CONF_AIR_FLOW_RATE: sensor.sensor_schema(
        unit_of_measurement="m/s",
        accuracy_decimals=1,
        icon="mdi:weather-windy",
    ),
    CONF_AIR_CONSUMPTION: sensor.sensor_schema(accuracy_decimals=1),
    CONF_MIN_AIR_FLOW_RATE: sensor.sensor_schema(
        unit_of_measurement="m/s",
        accuracy_decimals=1,
    ),
    CONF_MAX_AIR_FLOW_RATE: sensor.sensor_schema(
        unit_of_measurement="m/s",
        accuracy_decimals=1,
    ),
    CONF_SUPPLY_VOLTAGE: sensor.sensor_schema(
        unit_of_measurement=UNIT_VOLT,
        accuracy_decimals=1,
        device_class=DEVICE_CLASS_VOLTAGE,
    ),
    CONF_FIRMWARE_VERSION: sensor.sensor_schema(accuracy_decimals=1),
    CONF_DUCT_AREA_SENSOR: sensor.sensor_schema(
        unit_of_measurement="cm²",
        accuracy_decimals=2,
    ),
}

SETTER_MAP = {
    CONF_AMBIENT_TEMPERATURE: "set_ambient_temperature_sensor",
    CONF_HOTEND_TEMPERATURE: "set_hotend_temperature_sensor",
    CONF_TEMPERATURE_DIFFERENCE: "set_temperature_difference_sensor",
    CONF_HEAT_POWER: "set_heat_power_sensor",
    CONF_AIR_FLOW_RATE: "set_air_flow_rate_sensor",
    CONF_AIR_CONSUMPTION: "set_air_consumption_sensor",
    CONF_MIN_AIR_FLOW_RATE: "set_min_air_flow_rate_sensor",
    CONF_MAX_AIR_FLOW_RATE: "set_max_air_flow_rate_sensor",
    CONF_SUPPLY_VOLTAGE: "set_supply_voltage_sensor",
    CONF_FIRMWARE_VERSION: "set_firmware_version_sensor",
    CONF_DUCT_AREA_SENSOR: "set_duct_area_sensor",
}

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_CG_ANEM_ID): cv.use_id(CGAnem),
        **{cv.Optional(k): v for k, v in SENSOR_SCHEMAS.items()},
    }
)


async def to_code(config):
    parent = await cg.get_variable(config[CONF_CG_ANEM_ID])
    for key, setter in SETTER_MAP.items():
        if key in config:
            sens = await sensor.new_sensor(config[key])
            cg.add(getattr(parent, setter)(sens))

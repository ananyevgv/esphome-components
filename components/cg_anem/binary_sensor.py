import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import binary_sensor

from . import CGAnem, CONF_CG_ANEM_ID

DEPENDENCIES = ["cg_anem"]

CONF_STATUS_UP = "status_up"
CONF_STATUS_OV = "status_ov"
CONF_STATUS_WDT = "status_wdt"
CONF_STATUS_INCORRECT_TARING = "status_incorrect_taring"
CONF_STATUS_INCORRECT_TARING_RANGE = "status_incorrect_taring_range"

SETTER_MAP = {
    CONF_STATUS_UP: "set_status_up_binary_sensor",
    CONF_STATUS_OV: "set_status_ov_binary_sensor",
    CONF_STATUS_WDT: "set_status_wdt_binary_sensor",
    CONF_STATUS_INCORRECT_TARING: "set_status_incorrect_taring_binary_sensor",
    CONF_STATUS_INCORRECT_TARING_RANGE: "set_status_incorrect_taring_range_binary_sensor",
}

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_CG_ANEM_ID): cv.use_id(CGAnem),
        **{
            cv.Optional(k): binary_sensor.binary_sensor_schema()
            for k in SETTER_MAP
        },
    }
)


async def to_code(config):
    parent = await cg.get_variable(config[CONF_CG_ANEM_ID])
    for key, setter in SETTER_MAP.items():
        if key in config:
            bsens = await binary_sensor.new_binary_sensor(config[key])
            cg.add(getattr(parent, setter)(bsens))

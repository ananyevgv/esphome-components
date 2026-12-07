import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import binary_sensor
from esphome.const import CONF_ID

from . import cg_anem_ns, CGAnem, CGAnemBinarySensor, CONF_CG_ANEM_ID

DEPENDENCIES = ["cg_anem"]

CONF_STATUS_UP = "status_up"
CONF_STATUS_OV = "status_ov"
CONF_STATUS_WDT = "status_wdt"

STATUS_MAP = {
    CONF_STATUS_UP: "UP",
    CONF_STATUS_OV: "OV",
    CONF_STATUS_WDT: "WDT",
}


def cg_anem_binary_sensor_schema(**kwargs):
    return binary_sensor.binary_sensor_schema(**kwargs).extend(
        {cv.GenerateID(): cv.declare_id(CGAnemBinarySensor)}
    )


CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_CG_ANEM_ID): cv.use_id(CGAnem),
        **{
            cv.Optional(k): cg_anem_binary_sensor_schema()
            for k in STATUS_MAP
        },
    }
)


async def to_code(config):
    parent = await cg.get_variable(config[CONF_CG_ANEM_ID])
    for key, enum_name in STATUS_MAP.items():
        if key in config:
            conf = config[key]
            status_enum = cg.RawExpression(f"cg_anem::CGAnemStatus::{enum_name}")
            var = cg.new_Pvariable(conf[CONF_ID], parent, status_enum)
            await binary_sensor.register_binary_sensor(var, conf)

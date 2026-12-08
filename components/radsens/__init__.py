import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import i2c, switch
from esphome.const import (
    CONF_ADDRESS,
    CONF_ID,
)

from .const import (
    CONF_SENSITIVITY,
)

DEPENDENCIES = ["i2c"]
MULTI_CONF = True

CONF_RADSENS_ID = "radsens_id"

radsens_ns = cg.esphome_ns.namespace("radsens")

RadSensComponent = radsens_ns.class_(
    "RadSensComponent", cg.PollingComponent, i2c.I2CDevice 
)

CONFIG_SCHEMA = (
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(RadSensComponent),
            cv.Optional(CONF_ADDRESS): cv.i2c_address,
            # Ограничение по даташиту: 0-510 imp/uR. 0 = не менять настройку платы.
            cv.Optional(CONF_SENSITIVITY, default=0): cv.int_range(min=0, max=510),
        }
    )
    # Возвращаем 60 секунд, чтобы избежать потери импульсов при частом опросе.
    .extend(cv.polling_component_schema("60s"))
    .extend(i2c.i2c_device_schema(0x66))
)

async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await i2c.register_i2c_device(var, config)

    cg.add(var.set_sensitivity(config[CONF_SENSITIVITY]))
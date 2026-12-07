import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import i2c
from esphome.const import CONF_ID

DEPENDENCIES = ["i2c"]
AUTO_LOAD = ["sensor", "binary_sensor"]
MULTI_CONF = False

cg_anem_ns = cg.esphome_ns.namespace("cg_anem")

CGAnem = cg_anem_ns.class_("CGAnem", cg.PollingComponent, i2c.I2CDevice)
CGAnemSensor = cg_anem_ns.class_("CGAnemSensor", cg.PollingComponent)
CGAnemBinarySensor = cg_anem_ns.class_("CGAnemBinarySensor", cg.PollingComponent)

CONF_CG_ANEM_ID = "cg_anem_id"
CONF_DUCT_AREA = "duct_area"

CONFIG_SCHEMA = (
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(CGAnem),
            cv.Optional(CONF_DUCT_AREA, default=0.0): cv.float_,
        }
    )
    .extend(cv.polling_component_schema("10s"))
    .extend(i2c.i2c_device_schema(0x11))
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await i2c.register_i2c_device(var, config)
    cg.add(var.set_duct_area(config[CONF_DUCT_AREA]))

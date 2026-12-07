import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import i2c
from esphome.const import CONF_ID
from esphome import pins

DEPENDENCIES = ["i2c"]
AUTO_LOAD = ["sensor", "binary_sensor", "gpio"]
MULTI_CONF = False

cg_anem_ns = cg.esphome_ns.namespace("cg_anem")

# Основной компонент (в C++ класс называется CGAnemComponent)
CGAnem = cg_anem_ns.class_("CGAnemComponent", cg.PollingComponent, i2c.I2CDevice)

# Обёртки для сенсоров и бинарных сенсоров (в C++ их пока нет — см. примечание ниже)
CGAnemSensor = cg_anem_ns.class_("CGAnemSensor", cg.PollingComponent)
CGAnemBinarySensor = cg_anem_ns.class_("CGAnemBinarySensor", cg.PollingComponent)

CONF_CG_ANEM_ID = "cg_anem_id"
CONF_DUCT_AREA = "duct_area"
CONF_DIAMETER = "diameter"
CONF_SLEEP_PIN = "sleep_pin"
CONF_ENABLE_SLEEP = "enable_sleep"

CONFIG_SCHEMA = (
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(CGAnem),
            cv.Optional(CONF_DUCT_AREA): cv.float_,
            cv.Optional(CONF_DIAMETER): cv.float_,
            cv.Optional(CONF_SLEEP_PIN): pins.gpio_output_pin_schema,
            cv.Optional(CONF_ENABLE_SLEEP, default=False): cv.boolean,
        }
    )
    .extend(cv.polling_component_schema("10s"))
    .extend(i2c.i2c_device_schema(0x11))
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await i2c.register_i2c_device(var, config)

    if CONF_DUCT_AREA in config:
        cg.add(var.set_duct_area_cm2(config[CONF_DUCT_AREA]))

    if CONF_DIAMETER in config:
        cg.add(var.set_diameter_mm(config[CONF_DIAMETER]))

    if CONF_SLEEP_PIN in config:
        pin = await cg.gpio_pin_expression(config[CONF_SLEEP_PIN])
        cg.add(var.set_sleep_pin(pin))
        cg.add(var.set_enable_sleep(config[CONF_ENABLE_SLEEP]))

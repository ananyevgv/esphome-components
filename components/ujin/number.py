import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import number
from esphome.const import CONF_MIN_VALUE, CONF_MAX_VALUE, CONF_STEP
from . import ujin_ns, UjinComponent, CONF_UJIN_ID

UjinNumber = ujin_ns.class_("UjinNumber", number.Number, cg.Component)

CONF_SETTING = "setting"

CONFIG_SCHEMA = number.number_schema(UjinNumber).extend({
    cv.GenerateID(CONF_UJIN_ID): cv.use_id(UjinComponent),
    cv.Required(CONF_SETTING): cv.enum({
        "timer1": 0,
        "timer2": 1,
        "min_brightness1": 2,
        "max_brightness1": 3,
        "min_brightness2": 4,
        "max_brightness2": 5,
    }),
    cv.Optional(CONF_MIN_VALUE, default=0): cv.float_,
    cv.Optional(CONF_MAX_VALUE, default=65535): cv.float_,
    cv.Optional(CONF_STEP, default=1): cv.float_,
})

async def to_code(config):
    # ✅ Передаём min_value, max_value, step в new_number
    var = await number.new_number(
        config,
        min_value=config[CONF_MIN_VALUE],
        max_value=config[CONF_MAX_VALUE],
        step=config[CONF_STEP],
    )

    ujin = await cg.get_variable(config[CONF_UJIN_ID])
    cg.add(var.set_ujin_parent(ujin))
    cg.add(var.set_setting(config[CONF_SETTING]))
import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import text_sensor
from . import ujin_ns, UjinComponent, CONF_UJIN_ID

UjinTextSensor = ujin_ns.class_("UjinTextSensor", text_sensor.TextSensor, cg.Component)

CONF_TEXT_TYPE = "text_type"

CONFIG_SCHEMA = text_sensor.text_sensor_schema(UjinTextSensor).extend({
    cv.GenerateID(CONF_UJIN_ID): cv.use_id(UjinComponent),
    cv.Required(CONF_TEXT_TYPE): cv.enum({
        "external_input_status": 0,
        "operation_mode": 1,
        "dimming_mode": 2,
    }),
})

async def to_code(config):
    var = await text_sensor.new_text_sensor(config)

    ujin = await cg.get_variable(config[CONF_UJIN_ID])
    cg.add(var.set_ujin_parent(ujin))
    cg.add(var.set_text_type(config[CONF_TEXT_TYPE]))
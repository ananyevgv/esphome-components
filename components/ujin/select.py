import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import select
from . import ujin_ns, UjinComponent, CONF_UJIN_ID

UjinSelect = ujin_ns.class_("UjinSelect", select.Select, cg.Component)

CONF_SELECT_TYPE = "select_type"


SELECT_OPTIONS = {
    "operation_mode": ["Двойной", "Одиночный", "Локальный-удаленный", "Удаленный-локальный"],
    "dimming_mode": ["Оба канала", "Только канал 1", "Только канал 2", "Отключено"],
    "touch_sensitivity": ["Низкая", "Средняя", "Высокая"],
}


SELECT_TYPE_TO_INT = {
    "operation_mode": 0,
    "dimming_mode": 1,
    "touch_sensitivity": 2,
}

CONFIG_SCHEMA = select.select_schema(UjinSelect).extend({
    cv.GenerateID(CONF_UJIN_ID): cv.use_id(UjinComponent),
    cv.Required(CONF_SELECT_TYPE): cv.enum({
        "operation_mode": 0,
        "dimming_mode": 1,
        "touch_sensitivity": 2,
    }),
})

async def to_code(config):
    select_type = config[CONF_SELECT_TYPE]  
    options = SELECT_OPTIONS[select_type]   

    var = await select.new_select(config, options=options)

    ujin = await cg.get_variable(config[CONF_UJIN_ID])
    cg.add(var.set_ujin_parent(ujin))
    cg.add(var.set_select_type(SELECT_TYPE_TO_INT[select_type]))
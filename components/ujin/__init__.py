import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.const import CONF_ID, CONF_UART_ID
from esphome.components import uart

CODEOWNERS = ["@ujin"]
DEPENDENCIES = ["uart"]
MULTI_CONF = True

ujin_ns = cg.esphome_ns.namespace("ujin")
UjinComponent = ujin_ns.class_("UjinComponent", cg.Component, uart.UARTDevice)

CONF_UJIN_ID = "ujin_id"

CONFIG_SCHEMA = cv.Schema({
    cv.GenerateID(CONF_ID): cv.declare_id(UjinComponent),
    cv.Required(CONF_UART_ID): cv.use_id(uart.UARTComponent),
}).extend(cv.COMPONENT_SCHEMA)

async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    uart_component = await cg.get_variable(config[CONF_UART_ID])
    cg.add(var.set_uart_parent(uart_component))
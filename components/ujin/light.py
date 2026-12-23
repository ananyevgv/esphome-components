import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import light
from . import ujin_ns, UjinComponent, CONF_UJIN_ID

UjinLight = ujin_ns.class_("UjinLight", light.LightOutput, cg.Component)

CONF_CHANNEL = "channel"

# ✅ light_schema() автоматически объявляет ID для LightOutput (CONF_OUTPUT_ID)
#    и не конфликтует с LightState (CONF_ID)
CONFIG_SCHEMA = light.light_schema(
    UjinLight,
    type_=light.LightType.BRIGHTNESS_ONLY,
).extend({
    cv.GenerateID(CONF_UJIN_ID): cv.use_id(UjinComponent),
    cv.Required(CONF_CHANNEL): cv.int_range(min=1, max=2),
})

async def to_code(config):
    # ✅ Получаем ID output, автоматически сгенерированный light_schema()
    var = cg.new_Pvariable(config[light.CONF_OUTPUT_ID])
    await cg.register_component(var, config)

    ujin = await cg.get_variable(config[CONF_UJIN_ID])
    cg.add(var.set_ujin_parent(ujin))
    cg.add(var.set_channel(config[CONF_CHANNEL]))

    # ✅ register_light автоматически обработает связь LightState ↔ LightOutput
    await light.register_light(var, config)
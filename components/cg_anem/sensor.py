import esphome.codegen as cg
import esphome.config_validation as cv
from esphome import pins, automation
from esphome.components import i2c, sensor, binary_sensor
from esphome.const import (
    CONF_ID,
    CONF_SLEEP_PIN,
    DEVICE_CLASS_TEMPERATURE,
    DEVICE_CLASS_WIND_SPEED,
    DEVICE_CLASS_POWER,
    DEVICE_CLASS_VOLUME,
    DEVICE_CLASS_VOLTAGE,
    DEVICE_CLASS_PROBLEM,
    UNIT_CELSIUS,
    UNIT_WATT,
    UNIT_VOLT,
    UNIT_CUBIC_METER_PER_HOUR,
    STATE_CLASS_MEASUREMENT,
    ENTITY_CATEGORY_DIAGNOSTIC,
)

DEPENDENCIES = ["i2c"]
CODEOWNERS = ["@ananevgv"]
AUTO_LOAD = ["binary_sensor"]

# Константы
CONF_DUCT = "duct"
CONF_DIAMETER = "diameter"
CONF_ENABLE_SLEEP = "enable_sleep"

# Конфигурационные ключи для сенсоров
CONF_AMBIENT_TEMPERATURE = "ambient_temperature"
CONF_HOTEND_TEMPERATURE = "hotend_temperature"
CONF_TEMPERATURE_DIFFERENCE = "temperature_difference"
CONF_HEAT_POWER = "heat_power"
CONF_AIR_CONSUMPTION = "air_consumption"
CONF_AIR_FLOW_RATE = "air_flow_rate"
CONF_FIRMWARE_VERSION = "firmware_version"
CONF_MIN_AIR_FLOW_RATE = "min_air_flow_rate"
CONF_MAX_AIR_FLOW_RATE = "max_air_flow_rate"
CONF_SUPPLY_VOLTAGE = "supply_voltage"
CONF_DUCT_AREA = "duct_area"

# Конфигурационные ключи для бинарных сенсоров
CONF_STATUS_UP = "status_up"
CONF_STATUS_OV = "status_ov"
CONF_STATUS_WDT = "status_wdt"
CONF_STATUS_INCORRECT_TARING = "status_incorrect_taring"
CONF_STATUS_INCORRECT_TARING_RANGE = "status_incorrect_taring_range"

UNIT_METER_PER_SECOND = "m/s"
UNIT_EMPTY = ""
UNIT_CM2 = "cm²"

cg_anem_ns = cg.esphome_ns.namespace("cg_anem")
CGAnemComponent = cg_anem_ns.class_(
    "CGAnemComponent", cg.PollingComponent, i2c.I2CDevice
)

# Действия (аналоги сервисов старого custom-компонента)
SetDuctAreaAction = cg_anem_ns.class_("SetDuctAreaAction", automation.Action)
ResetMinMaxAction = cg_anem_ns.class_("ResetMinMaxAction", automation.Action)
SetI2CAddressAction = cg_anem_ns.class_("SetI2CAddressAction", automation.Action)


# ---- Валидатор диаметра ----
def validate_diameter_mm(value):
    if isinstance(value, str):
        v = value.strip().lower().replace(" ", "")
        if v.endswith("mm"):
            return float(v[:-2])
        if v.endswith("cm"):
            return float(v[:-2]) * 10.0
        if v.endswith("m"):
            return float(v[:-1]) * 1000.0
        return float(v)
    return float(value)


def binary_sensor_schema():
    return binary_sensor.binary_sensor_schema(
        device_class=DEVICE_CLASS_PROBLEM,
        entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
    )


CONFIG_SCHEMA = (
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(CGAnemComponent),

            cv.Optional(CONF_DUCT): cv.All(
                cv.float_range(min=0.01, max=10000),
            ),
            cv.Optional(CONF_DIAMETER): cv.All(
                validate_diameter_mm,
                cv.float_range(min=1, max=1000),
            ),

            cv.Optional(CONF_SLEEP_PIN): pins.gpio_output_pin_schema,
            cv.Optional(CONF_ENABLE_SLEEP, default=False): cv.boolean,

            # Сенсоры
            cv.Optional(CONF_AMBIENT_TEMPERATURE): sensor.sensor_schema(
                device_class=DEVICE_CLASS_TEMPERATURE,
                unit_of_measurement=UNIT_CELSIUS,
                accuracy_decimals=1,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_HOTEND_TEMPERATURE): sensor.sensor_schema(
                device_class=DEVICE_CLASS_TEMPERATURE,
                unit_of_measurement=UNIT_CELSIUS,
                accuracy_decimals=1,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_TEMPERATURE_DIFFERENCE): sensor.sensor_schema(
                unit_of_measurement=UNIT_CELSIUS,
                accuracy_decimals=1,
                state_class=STATE_CLASS_MEASUREMENT,
                entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
            ),
            cv.Optional(CONF_AIR_FLOW_RATE): sensor.sensor_schema(
                device_class=DEVICE_CLASS_WIND_SPEED,
                unit_of_measurement=UNIT_METER_PER_SECOND,
                accuracy_decimals=1,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_MIN_AIR_FLOW_RATE): sensor.sensor_schema(
                device_class=DEVICE_CLASS_WIND_SPEED,
                unit_of_measurement=UNIT_METER_PER_SECOND,
                accuracy_decimals=1,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_MAX_AIR_FLOW_RATE): sensor.sensor_schema(
                device_class=DEVICE_CLASS_WIND_SPEED,
                unit_of_measurement=UNIT_METER_PER_SECOND,
                accuracy_decimals=1,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_HEAT_POWER): sensor.sensor_schema(
                device_class=DEVICE_CLASS_POWER,
                unit_of_measurement=UNIT_WATT,
                accuracy_decimals=3,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_SUPPLY_VOLTAGE): sensor.sensor_schema(
                device_class=DEVICE_CLASS_VOLTAGE,
                unit_of_measurement=UNIT_VOLT,
                accuracy_decimals=1,
                state_class=STATE_CLASS_MEASUREMENT,
                entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
            ),
            cv.Optional(CONF_AIR_CONSUMPTION): sensor.sensor_schema(
                device_class=DEVICE_CLASS_VOLUME,
                unit_of_measurement=UNIT_CUBIC_METER_PER_HOUR,
                accuracy_decimals=3,
                state_class=STATE_CLASS_MEASUREMENT,
            ),
            cv.Optional(CONF_FIRMWARE_VERSION): sensor.sensor_schema(
                unit_of_measurement=UNIT_EMPTY,
                accuracy_decimals=1,
                entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
            ),
            cv.Optional(CONF_DUCT_AREA): sensor.sensor_schema(
                unit_of_measurement=UNIT_CM2,
                accuracy_decimals=2,
                state_class=STATE_CLASS_MEASUREMENT,
                entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
            ),

            # Бинарные сенсоры
            cv.Optional(CONF_STATUS_UP): binary_sensor_schema(),
            cv.Optional(CONF_STATUS_OV): binary_sensor_schema(),
            cv.Optional(CONF_STATUS_WDT): binary_sensor_schema(),
            cv.Optional(CONF_STATUS_INCORRECT_TARING): binary_sensor_schema(),
            cv.Optional(CONF_STATUS_INCORRECT_TARING_RANGE): binary_sensor_schema(),
        }
    )
    .extend(cv.polling_component_schema("1s"))
    .extend(i2c.i2c_device_schema(0x11))
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await i2c.register_i2c_device(var, config)

    if CONF_DUCT in config:
        cg.add(var.set_duct_area(config[CONF_DUCT]))
    elif CONF_DIAMETER in config:
        cg.add(var.set_diameter(config[CONF_DIAMETER]))

    if CONF_SLEEP_PIN in config:
        sleep_pin = await cg.gpio_pin_expression(config[CONF_SLEEP_PIN])
        cg.add(var.set_sleep_pin(sleep_pin))

    if CONF_ENABLE_SLEEP in config:
        cg.add(var.set_enable_sleep(config[CONF_ENABLE_SLEEP]))

    sensors = [
        (CONF_AMBIENT_TEMPERATURE, var.set_ambient_temperature_sensor),
        (CONF_HOTEND_TEMPERATURE, var.set_hotend_temperature_sensor),
        (CONF_TEMPERATURE_DIFFERENCE, var.set_temperature_difference_sensor),
        (CONF_AIR_FLOW_RATE, var.set_air_flow_rate_sensor),
        (CONF_MIN_AIR_FLOW_RATE, var.set_min_air_flow_rate_sensor),
        (CONF_MAX_AIR_FLOW_RATE, var.set_max_air_flow_rate_sensor),
        (CONF_HEAT_POWER, var.set_heat_power_sensor),
        (CONF_SUPPLY_VOLTAGE, var.set_supply_voltage_sensor),
        (CONF_FIRMWARE_VERSION, var.set_firmware_version_sensor),
        (CONF_AIR_CONSUMPTION, var.set_air_consumption_sensor),
        (CONF_DUCT_AREA, var.set_duct_area_sensor),
    ]

    for key, setter in sensors:
        if key in config:
            sens = await sensor.new_sensor(config[key])
            cg.add(setter(sens))

    binary_sensors = [
        (CONF_STATUS_UP, var.set_status_up_binary_sensor),
        (CONF_STATUS_OV, var.set_status_ov_binary_sensor),
        (CONF_STATUS_WDT, var.set_status_wdt_binary_sensor),
        (CONF_STATUS_INCORRECT_TARING, var.set_status_incorrect_taring_binary_sensor),
        (CONF_STATUS_INCORRECT_TARING_RANGE, var.set_status_incorrect_taring_range_binary_sensor),
    ]

    for key, setter in binary_sensors:
        if key in config:
            sens = await binary_sensor.new_binary_sensor(config[key])
            cg.add(setter(sens))


# ---- Действия (аналоги сервисов старого компонента) ----

@automation.register_action(
    "cg_anem.set_duct_area",
    SetDuctAreaAction,
    cv.maybe_simple_value(
        {
            cv.GenerateID(): cv.use_id(CGAnemComponent),
            cv.Required("area"): cv.templatable(cv.float_range(min=0.01, max=10000)),
        },
        key="area",
    ),
    synchronous=True,
)
async def set_duct_area_to_code(config, action_id, template_arg, args):
    var = cg.new_Pvariable(action_id, template_arg)
    await cg.register_parented(var, config[CONF_ID])
    templ = await cg.templatable(config["area"], args, float)
    cg.add(var.set_area(templ))
    return var


@automation.register_action(
    "cg_anem.reset_min_max",
    ResetMinMaxAction,
    cv.Schema({cv.GenerateID(): cv.use_id(CGAnemComponent)}),
    synchronous=True,
)
async def reset_min_max_to_code(config, action_id, template_arg, args):
    var = cg.new_Pvariable(action_id, template_arg)
    await cg.register_parented(var, config[CONF_ID])
    return var


@automation.register_action(
    "cg_anem.set_i2c_address",
    SetI2CAddressAction,
    cv.maybe_simple_value(
        {
            cv.GenerateID(): cv.use_id(CGAnemComponent),
            cv.Required("address"): cv.templatable(
                cv.All(cv.int_, cv.Range(min=0x05, max=0x75))
            ),
        },
        key="address",
    ),
    synchronous=True,
)
async def set_i2c_address_to_code(config, action_id, template_arg, args):
    var = cg.new_Pvariable(action_id, template_arg)
    await cg.register_parented(var, config[CONF_ID])
    templ = await cg.templatable(config["address"], args, cg.uint8)
    cg.add(var.set_address(templ))
    return var
@automation.register_action(
    "cg_anem.reset_min_max",
    ResetMinMaxAction,
    cv.Schema({cv.GenerateID(): cv.use_id(CGAnemComponent)}),
    synchronous=True,
)
async def reset_min_max_to_code(config, action_id, template_arg, args):
    var = cg.new_Pvariable(action_id, template_arg)
    await cg.register_parented(var, config[CONF_ID])
    return var


@automation.register_action(
    "cg_anem.set_i2c_address",
    SetI2CAddressAction,
    cv.maybe_simple_value(
        {
            cv.GenerateID(): cv.use_id(CGAnemComponent),
            cv.Required("address"): cv.templatable(
                cv.All(cv.int_, cv.Range(min=0x05, max=0x75))
            ),
        },
        key="address",
    ),
    synchronous=False,
)
async def set_i2c_address_to_code(config, action_id, template_arg, args):
    var = cg.new_Pvariable(action_id, template_arg)
    await cg.register_parented(var, config[CONF_ID])
    templ = await cg.templatable(config["address"], args, cg.uint8)
    cg.add(var.set_address(templ))
    return var

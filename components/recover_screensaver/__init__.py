"""Recover screensaver: the ESPHome side. It hands the plugin the screen's backlight (plugin.yaml)."""

import esphome.codegen as cg
from esphome.components import light, output, smart_display
import esphome.config_validation as cv
from esphome.const import CONF_ID, CONF_LIGHT, CONF_OUTPUT

DEPENDENCIES = ["smart_display"]

ns = cg.esphome_ns.namespace("recover_screensaver")
RecoverScreensaver = ns.class_("RecoverScreensaver", cg.Component)

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(RecoverScreensaver),
        cv.Required(CONF_OUTPUT): cv.use_id(output.FloatOutput),
        cv.Required(CONF_LIGHT): cv.use_id(light.LightState),
    }
).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    # The plugin holds the output at 0 through its power limits, which ESPHome compiles in only when asked.
    cg.add_define("USE_OUTPUT_FLOAT_POWER_SCALING")
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    cg.add(var.set_output(await cg.get_variable(config[CONF_OUTPUT])))
    cg.add(var.set_light(await cg.get_variable(config[CONF_LIGHT])))
    await smart_display.register_plugin(var, __file__)

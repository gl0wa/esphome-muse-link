import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.const import CONF_ID

DEPENDENCIES = ["wifi"]
AUTO_LOAD = []

muse_link_ns = cg.esphome_ns.namespace("muse_link")
MuseLinkComponent = muse_link_ns.class_("MuseLinkComponent", cg.Component)

CONF_SDK_TOKEN = "sdk_token"
CONF_DEVICE_NAME = "device_name"

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(MuseLinkComponent),
        # Each user builds with their own Muse Gadget SDK token.
        # Keep it in ESPHome secrets; never commit it.
        cv.Required(CONF_SDK_TOKEN): cv.string,
        cv.Optional(CONF_DEVICE_NAME, default="ESPHome Muse Link"): cv.string,
    }
).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    cg.add(var.set_device_name(config[CONF_DEVICE_NAME]))
    # Token is intentionally not emitted yet: milestone 2 wires pairing/session.

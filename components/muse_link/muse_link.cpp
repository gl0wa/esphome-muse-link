#include "muse_link.h"
#include "esphome/core/log.h"

namespace esphome {
namespace muse_link {

static const char *const TAG = "muse_link";

void MuseLinkComponent::setup() {
  ESP_LOGI(TAG, "muse_link skeleton up (device_name=%s)", device_name_.c_str());
}

void MuseLinkComponent::loop() {}

void MuseLinkComponent::dump_config() {
  ESP_LOGCONFIG(TAG, "Muse Link:");
  ESP_LOGCONFIG(TAG, "  Device name: %s", device_name_.c_str());
  ESP_LOGCONFIG(TAG, "  State: skeleton (no pairing/session/tunnel yet)");
}

}  // namespace muse_link
}  // namespace esphome

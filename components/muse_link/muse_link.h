#pragma once
#include "esphome/core/component.h"
#include <string>

namespace esphome {
namespace muse_link {

// Milestone 1 skeleton: proves the component builds and runs co-resident
// with ESPHome API/web_server on ESP32-S3 + PSRAM. Pairing, Noise session
// and the LAN tunnel land in later milestones.
class MuseLinkComponent : public Component {
 public:
  void set_device_name(const std::string &name) { device_name_ = name; }
  void setup() override;
  void loop() override;
  void dump_config() override;
  float get_setup_priority() const override { return setup_priority::AFTER_WIFI; }

 protected:
  std::string device_name_;
};

}  // namespace muse_link
}  // namespace esphome

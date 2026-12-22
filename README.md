# esphome-muse-link

ESPHome external component that aims to give an existing ESPHome device
Muse Home Link functionality: local-network discovery and a tunnel so Muse
can reach supported LAN devices, while the device keeps its ESPHome
entities.

Status: early development, not usable yet. The current `muse_link`
component is a skeleton: it compiles and logs that it is up, but there is
no pairing, session, discovery, or tunnel yet.

Verified 2026-12-22: skeleton compiles and runs on an M5Stack CoreS3 SE via ESPHome OTA (dashboard ESPHome 2026.11.0, firmware 1,261,888 bytes, heap free 258,512 B, PSRAM free 8,385,536 B, no crash loop). Skeleton also compiles with ESPHome 2026.12.2 /
ESP-IDF 6.1.1 for ESP32-S3 (16MB flash, 8MB quad PSRAM) alongside
`api:` and `web_server:` — firmware.ota.bin 846,592 bytes, ~237KB
DIRAM remaining.

## Requirements (planned)

- ESP32-S3 (or C5) with PSRAM, 8MB+ flash, always-on
- ESP-IDF framework
- Your own Muse Gadget SDK token, kept in ESPHome secrets

## Usage (once published)

```yaml
external_components:
  - source: github://gl0wa/esphome-muse-link
    components: [muse_link]

muse_link:
  sdk_token: !secret muse_sdk_token
  device_name: "ESPHome Muse Link"
```

Never commit your SDK token. Each user builds with their own token,
under the Muse Gadget SDK terms (personal, non-commercial use; this is
an unofficial community component, not a supported Muse product).

See PLAN.md for milestones and design notes.

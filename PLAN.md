# ESPHome Muse Link component — plan

Goal: public ESPHome external component so existing compatible ESPHome devices
(ESP32-S3/C5-class, PSRAM, 8MB+ flash, always-on) gain Muse Home Link
functionality: pairing, encrypted session, home-network tunnel, LAN discovery —
while keeping their ESPHome entities/OTA.

## Decisions (2026-12-22)
- Dev board: spare M5Stack StampS3. Confirmed plain Stamp-S3A S007-V033: ESP32-S3FN8,
  8MB flash, NO PSRAM -> upstream tunnel does not fit; skeleton/pairing/
  entity work + stretch target only. StampS3 BAT/Mini DIP (N8R8) has 8MB
  PSRAM and would qualify. Reference tunnel board: CoreS3 SE chosen 2026-12-22 (online, tunnel up,
  PSRAM free ~3.9MB, internal heap free ~44KB under Muse firmware).
  Back up its 16MB Muse Gadget firmware before ESPHome baseline flash.
  A cheap dedicated S3 N16R8 board may still be bought to restore gadget. Flash ESPHome baseline
  first (api + ota + web_server + logger), NOT Muse firmware. USB stays the
  recovery/serial-log path; OTA is for iteration once baseline is proven.
- Source of truth: git repo (to become public). ESPHome dashboard at
  the ESPHome dashboard is build/OTA/logs surface, not source of truth.
- Access: Dashboard is build/OTA/logs surface; USB stays recovery/serial path.
- Secrets: Wi-Fi/API/OTA/SDK token only in ESPHome secrets / local files,
  never in git, chat, or the public repo. Each user builds with own SDK token.

## SDK audit notes (muse-gadget-sdk @ dfff3ea, 2026-12-20)
- esp32/main/app.c is ~7.9k lines; session/tunnel/pairing/discovery are in
  main/ (noise_control.cpp ~5.8k, ble_server.c, wifi_mgr.c, config_store.c,
  net_discovery.c, link_pairing.c, tunnel_netif.c, noise_tunnel.cpp,
  tunnel_relay.c), not a clean library. Extraction is the work.
- Reusable components exist: noise_core, noise_device_key_auth, network_proxy.
- Muse pins ESP-IDF 6.0.3; ESPHome 2026.12 defaults to ESP-IDF 6.1.1.
  Close enough to attempt; expect sdkconfig/mbedtls/lwIP reconciliation.
- Tunnel requires PSRAM; no-PSRAM builds compile it out.

## Milestones
0. Baseline: ESPHome on spare S3, OTA + logs verified, RAM/flash headroom noted.
1. Spike: component skeleton builds in ESPHome (esp-idf, S3) with vendored
   noise_core; no pairing yet. Kill criterion: doesn't fit co-resident.
2. Pairing + control session (BLE pairing or token-in-secrets + app pairing),
   device.health/discover advertised.
3. Tunnel: NAPT/netif + discovery; Muse reaches a LAN HTTP device through it.
4. Hardening: kill-switch entity, opt-in config, docs, example YAMLs
   (CoreS3, Voice PE), security notes, token terms disclaimer.
5. Public repo release.

## Baseline measured 2026-12-22 (CoreS3 SE, ESPHome 2026.11.0 dashboard OTA)
- OTA install from dashboard works; device came back online, no crash loop.
- Config: esp-idf, 16MB flash, PSRAM quad 80MHz (8192KB available), encrypted API,
  web_server, debug sensors, DEBUG logger.
- Firmware 1,211,377 bytes (7.2% of 16.7MB); static RAM 64,356/327,680 (19.6%).
- Runtime: Heap Free 261,644 B, Largest Block 114,688 B, PSRAM Free 8,385,508 B.
- Note: api key + fallback AP password are literal in dashboard YAML (masked);
  move to secrets.yaml. No OTA password; dashboard suggests encrypted OTA.

## Skeleton compile measured 2026-12-22
- ESPHome 2026.12.2 / ESP-IDF 6.1.1, ESP32-S3 16MB flash, 8MB quad PSRAM.
- Config valid; compile success; muse_link.cpp built and linked.
- firmware.ota.bin 846,592 bytes; flash 10.4% of OTA slot; RAM (DIRAM)
  30.7% used, ~237KB remaining. RAM is the budget to watch for session/tunnel.
- Not yet flashed to a device; no pairing/session/tunnel yet.

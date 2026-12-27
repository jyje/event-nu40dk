#include "KaraokeBle.h"

#include <atomic>
#include <bluefruit.h>

namespace {
// The web app uses the same UUIDs in app.js.
BLEService service("b4d28df0-a7e1-4de9-9550-c6c626eab100");
BLECharacteristic control("b4d28df0-a7e1-4de9-9550-c6c626eab101", CHR_PROPS_WRITE, 1, true);
BLECharacteristic state("b4d28df0-a7e1-4de9-9550-c6c626eab102", CHR_PROPS_READ | CHR_PROPS_NOTIFY, 1, true);
BLECharacteristic volume("b4d28df0-a7e1-4de9-9550-c6c626eab103", CHR_PROPS_READ | CHR_PROPS_WRITE, 1, true);
std::atomic<uint8_t> pendingVolume{NO_VOLUME_COMMAND};
std::atomic<uint8_t> pendingCommand{NO_SONG_COMMAND};

void receiveCommand(uint16_t, BLECharacteristic*, uint8_t* data, uint16_t length) {
  if (length == 1 && data[0] <= CAROL_COUNT) {
    pendingCommand.store(data[0], std::memory_order_relaxed);
  }
}
void receiveVolume(uint16_t, BLECharacteristic*, uint8_t* data, uint16_t length) {
  if (length == 1) {
    const uint8_t level = min(data[0], MAX_VOLUME);
    if (level != data[0]) volume.write8(level);
    pendingVolume.store(level, std::memory_order_relaxed);
  }
}
}

bool beginKaraokeBle() {
  if (!Bluefruit.begin()) {
    return false;
  }
  Bluefruit.setName("Santa Cat");
  Bluefruit.autoConnLed(false);

  control.setPermission(SECMODE_NO_ACCESS, SECMODE_OPEN);
  control.setWriteCallback(receiveCommand);
  state.setPermission(SECMODE_OPEN, SECMODE_NO_ACCESS);
  volume.setPermission(SECMODE_OPEN, SECMODE_OPEN);
  volume.setWriteCallback(receiveVolume);
  if (service.begin() != 0 || control.begin() != 0 || state.begin() != 0 || volume.begin() != 0) {
    return false;
  }
  state.write8(0);
  volume.write8(MAX_VOLUME);

  Bluefruit.Advertising.addFlags(BLE_GAP_ADV_FLAGS_LE_ONLY_GENERAL_DISC_MODE);
  Bluefruit.Advertising.addService(service);
  Bluefruit.ScanResponse.addName();
  Bluefruit.Advertising.restartOnDisconnect(true);
  return Bluefruit.Advertising.start(0);
}

uint8_t takeSongCommand() {
  return pendingCommand.exchange(NO_SONG_COMMAND, std::memory_order_relaxed);
}

uint8_t takeVolumeCommand() {
  return pendingVolume.exchange(NO_VOLUME_COMMAND, std::memory_order_relaxed);
}

void publishSongState(uint8_t song) {
  state.write8(song);
  state.notify8(song);
}

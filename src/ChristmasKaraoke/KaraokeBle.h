#pragma once

#include <stdint.h>

constexpr uint8_t CAROL_COUNT = 3;
constexpr uint8_t NO_SONG_COMMAND = 0xff;

constexpr uint8_t MAX_VOLUME = 100;
constexpr uint8_t NO_VOLUME_COMMAND = 0xff;

bool beginKaraokeBle();
uint8_t takeSongCommand();
uint8_t takeVolumeCommand();
void publishSongState(uint8_t song);

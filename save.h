
#ifndef MAHDI_TROPHY_SAVE_H
#define MAHDI_TROPHY_SAVE_H

#include <stdint.h>
#include <stdbool.h>

// Save file version
#define SAVE_VERSION 1

// Save file identifier
#define SAVE_MAGIC 0x4D485450

// Game progress data
struct GameProgress
{
    uint32_t magic;
    uint32_t version;

    uint64_t clicks;

    uint32_t trophiesUnlocked;
    uint32_t specialTrophyUnlocked;
};

// Load saved game progress
bool ProgressLoad(GameProgress* progress);

// Save current game progress
bool ProgressSave(const GameProgress* progress);

// Reset game progress
void ProgressReset(GameProgress* progress);

#endif

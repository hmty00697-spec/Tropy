
#ifndef MAHDI_TROPHY_SAVE_H
#define MAHDI_TROPHY_SAVE_H

#include <stdint.h>
#include <stdbool.h>

#define SAVE_VERSION 2
#define SAVE_MAGIC 0x4D485450

struct GameProgress
{
    uint32_t magic;
    uint32_t version;

    uint64_t clicks;

    uint32_t trophiesUnlocked;
    uint32_t specialTrophyUnlocked;

    uint32_t totalGamesOpened;
    uint32_t reserved;
};

bool ProgressLoad(GameProgress* progress);
bool ProgressSave(const GameProgress* progress);
void ProgressReset(GameProgress* progress);

#endif

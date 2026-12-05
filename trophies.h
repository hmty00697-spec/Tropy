
#ifndef MAHDI_TROPHY_TROPHIES_H
#define MAHDI_TROPHY_TROPHIES_H

#include <stdint.h>

#define TOTAL_TROPHIES 100
#define CLICKS_PER_TROPHY 50
#define MAX_CLICKS 5000

inline uint32_t TrophyUnlockedCount(uint64_t clicks)
{
    uint64_t count = clicks / CLICKS_PER_TROPHY;

    if (count > TOTAL_TROPHIES)
        count = TOTAL_TROPHIES;

    return (uint32_t)count;
}

inline bool TrophyIsUnlocked(uint64_t clicks, uint32_t trophyID)
{
    if (trophyID < 1 || trophyID > TOTAL_TROPHIES)
        return false;

    return clicks >=
        ((uint64_t)trophyID * CLICKS_PER_TROPHY);
}

inline uint64_t TrophyRequiredClicks(uint32_t trophyID)
{
    if (trophyID < 1 || trophyID > TOTAL_TROPHIES)
        return 0;

    return (uint64_t)trophyID * CLICKS_PER_TROPHY;
}

inline uint64_t TrophyRemainingClicks(uint64_t clicks)
{
    if (clicks >= MAX_CLICKS)
        return 0;

    return CLICKS_PER_TROPHY -
        (clicks % CLICKS_PER_TROPHY);
}

#endif

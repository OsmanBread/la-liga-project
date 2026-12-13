#include <stddef.h>
#include "minutes.h"
#include "../6-records/records.h"
#include "../5-matches/matches.h"
#include "../8-profile/profile.h"

bool isValidMinutes(int minutes)
{
    return minutes >= MIN_MINUTES && minutes <= MAX_MINUTES;
}

bool setMinutes(int matchId, int playerId, int minutes)
{
    if (!isValidMinutes(minutes))
        return false;

    Player *player = getPlayerById(playerId);
    if (player == NULL)
        return false;

    PlayerRecord *record = addPlayerRecord(matchId, playerId);
    if (record == NULL)
        return false;

    /* Overwrite this match's minutes while keeping the overall total correct. */
    player->minutes += minutes - record->minutes;
    record->minutes = minutes;
    return true;
}

int getMinutesInMatch(int matchId, int playerId)
{
    Match *match = getMatchById(matchId);
    if (match == NULL || getPlayerById(playerId) == NULL)
        return -1;

    for (int i = 0; i < match->recordCount; i++) {
        if (match->playerRecords[i].playerId == playerId)
            return match->playerRecords[i].minutes;
    }
    return 0;
}

int getTotalMinutes(int playerId)
{
    Player *player = getPlayerById(playerId);
    return player == NULL ? -1 : player->minutes;
}

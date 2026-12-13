#include <stddef.h>
#include <stdbool.h>
#include "league.h"

Player *getPlayerById(int playerId);
Match *getMatchById(int matchId);
PlayerRecord *addPlayerRecord(int matchId, int playerId);

bool isValidMinutes(int minutes)
{
    return minutes >= 0 && minutes <= 90;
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

    player->minutes += minutes - record->minutes;
    record->minutes = minutes;
    return true;
}

int getMinutesInMatch(int matchId, int playerId)
{
    Match *match = getMatchById(matchId);
    if (match == NULL || getPlayerById(playerId) == NULL)
        return -1;

    for (int i = 0; i < match->recordCount; i++)
    {
        if (match->playerRecords[i].playerId == playerId)
            return match->playerRecords[i].minutes;
    }
    return 0;
}

int getTotalMinutes(int playerId)
{
    Player *player = getPlayerById(playerId);
    if (player == NULL)
        return -1;

    return player->minutes;
}

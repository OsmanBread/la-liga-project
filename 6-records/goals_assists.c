#include <stddef.h>
#include "records.h"
#include "../4-players/players.h"
#include "../5-matches/matches.h"

Player *getPlayerById(int playerId);
Match *getMatchById(int matchId);

PlayerRecord *addPlayerRecord(int matchId, int playerId)
{
    Match *match = getMatchById(matchId);
    Player *player = getPlayerById(playerId);

    if (match == NULL || player == NULL)
        return NULL;

    if (match->played == false)
        return NULL;

    if (player->teamId != match->homeTeamId &&
        player->teamId != match->awayTeamId)
        return NULL;

    for (int i = 0; i < match->recordCount; i++)
    {
        if (match->playerRecords[i].playerId == playerId)
            return &match->playerRecords[i];
    }

    if (match->recordCount >= MAX_RECORDS)
        return NULL;

    int i = match->recordCount;
    match->playerRecords[i].playerId = playerId;
    match->playerRecords[i].goals = 0;
    match->playerRecords[i].assists = 0;
    match->playerRecords[i].minutes = 0;
    match->recordCount++;

    return &match->playerRecords[i];
}

bool recordGoals(int matchId, int playerId, int goals)
{
    if (goals < 0)
        return false;

    Player *player = getPlayerById(playerId);
    if (player == NULL)
        return false;

    PlayerRecord *record = addPlayerRecord(matchId, playerId);
    if (record == NULL)
        return false;

    record->goals += goals;
    player->goals += goals;
    return true;
}

bool recordAssists(int matchId, int playerId, int assists)
{
    if (assists < 0)
        return false;

    Player *player = getPlayerById(playerId);
    if (player == NULL)
        return false;

    PlayerRecord *record = addPlayerRecord(matchId, playerId);
    if (record == NULL)
        return false;

    record->assists += assists;
    player->assists += assists;
    return true;
}

int getPlayerGoals(int playerId)
{
    Player *player = getPlayerById(playerId);
    if (player == NULL)
        return -1;
    return player->goals;
}

int getPlayerAssists(int playerId)
{
    Player *player = getPlayerById(playerId);
    if (player == NULL)
        return -1;
    return player->assists;
}

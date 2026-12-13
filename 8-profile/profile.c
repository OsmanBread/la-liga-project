#include <stdio.h>
#include "profile.h"
#include "../3-teams/teams.h"

static const char *positionName(Position position)
{
    switch (position) {
        case GK: return "GK";
        case DF: return "DF";
        case MF: return "MF";
        case FW: return "FW";
    }
    return "?";
}

Player *getPlayerById(int playerId)
{
    for (int i = 0; i < players.count; i++) {
        if (players.items[i].id == playerId)
            return &players.items[i];
    }
    return NULL;
}

int getPlayerMatchesCount(int playerId)
{
    int count = 0;

    for (int i = 0; i < matches.count; i++) {
        for (int j = 0; j < matches.items[i].recordCount; j++) {
            if (matches.items[i].playerRecords[j].playerId == playerId) {
                count++;
                break;
            }
        }
    }
    return count;
}

PlayerProfile getPlayerProfile(int playerId)
{
    PlayerProfile profile = {0};
    profile.id = -1;

    const Player *player = getPlayerById(playerId);
    if (player == NULL)
        return profile;

    const Team *team = getTeamById(player->teamId);

    profile.id = player->id;
    snprintf(profile.name, sizeof profile.name, "%s", player->name);
    snprintf(profile.teamName, sizeof profile.teamName, "%s",
             team != NULL ? team->name : "Unknown");
    profile.position = player->position;
    profile.number   = player->number;
    profile.goals    = player->goals;
    profile.assists  = player->assists;
    profile.minutes  = player->minutes;
    profile.matches  = getPlayerMatchesCount(playerId);

    return profile;
}

void printPlayerProfile(int playerId)
{
    PlayerProfile p = getPlayerProfile(playerId);

    if (p.id == -1) {
        printf("[!] Player with ID %d not found.\n", playerId);
        return;
    }

    printf("==================================================\n");
    printf("                  PLAYER PROFILE\n");
    printf("==================================================\n");
    printf("Name     : %s\n", p.name);
    printf("Team     : %s\n", p.teamName);
    printf("Number   : %d\n", p.number);
    printf("Position : %s\n", positionName(p.position));
    printf("--------------------------------------------------\n");
    printf("Matches  : %d\n", p.matches);
    printf("Goals    : %d\n", p.goals);
    printf("Assists  : %d\n", p.assists);
    printf("Minutes  : %d\n", p.minutes);
    printf("==================================================\n");
}

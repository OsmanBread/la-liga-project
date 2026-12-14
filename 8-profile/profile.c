///* profile.c - player profile.  Owner: member 8 */
//#include <stdio.h>
//#include <string.h>
//
//#include "profile.h"
//#include "../3-teams/teams.h"
//
///* ---------- position name for printing ---------- */
//static const char *positionName(Position position)
//{
//    switch (position) {
//    case GK: return "GK";
//    case DF: return "DF";
//    case MF: return "MF";
//    case FW: return "FW";
//    }
//    return "?";
//}
//
///* ---------- getPlayerById: NULL if not found ---------- */
//Player *getPlayerById(int playerId)
//{
//    int i;
//
//    for (i = 0; i < players.count; i++) {
//        if (players.items[i].id == playerId) {
//            return &players.items[i];
//        }
//    }
//    return NULL;
//}
//
///* ---------- getPlayerMatchesCount: matches he has a line in ---------- */
//int getPlayerMatchesCount(int playerId)
//{
//    int i, j, count = 0;
//
//    if (getPlayerById(playerId) == NULL) {
//        return 0;
//    }
//    for (i = 0; i < matches.count; i++) {
//        for (j = 0; j < matches.items[i].recordCount; j++) {
//            if (matches.items[i].playerRecords[j].playerId == playerId) {
//                count++;
//                break;
//            }
//        }
//    }
//    return count;
//}
//
///* ---------- getPlayerProfile: the player plus his totals ---------- */
//PlayerProfile getPlayerProfile(int playerId)
//{
//    PlayerProfile profile;
//    Player *player;
//    Team *team;
//
//    memset(&profile, 0, sizeof profile);
//
//    player = getPlayerById(playerId);
//    if (player == NULL) {
//        profile.id = -1;
//        return profile;
//    }
//
//    team = getTeamById(player->teamId);
//    profile.id       = player->id;
//    snprintf(profile.name, MAX_NAME, "%s", player->name);
//    snprintf(profile.teamName, MAX_NAME, "%s", team != NULL ? team->name : "");
//    profile.position = player->position;
//    profile.number   = player->number;
//    profile.goals    = player->goals;
//    profile.assists  = player->assists;
//    profile.minutes  = player->minutes;
//    profile.matches  = getPlayerMatchesCount(playerId);
//    return profile;
//}
//
///* ---------- printPlayerProfile: the full profile page ---------- */
//void printPlayerProfile(int playerId)
//{
//    PlayerProfile profile = getPlayerProfile(playerId);
//
//    if (profile.id == -1) {
//        printf("Player not found.\n");
//        return;
//    }
//
//    printf("----------------------------------------\n");
//    printf(" #%-3d %s\n", profile.number, profile.name);
//    printf(" %s  |  %s  |  shirt %d\n", profile.teamName,
//           positionName(profile.position), profile.number);
//    printf("----------------------------------------\n");
//    printf(" Matches : %d\n", profile.matches);
//    printf(" Goals   : %d\n", profile.goals);
//    printf(" Assists : %d\n", profile.assists);
//    printf(" Minutes : %d\n", profile.minutes);
//    printf("----------------------------------------\n");
//}
#include <stdio.h>
#include "profile.h"
#include "../3-teams/teams.h"

static const char* positionName(Position position)
{
    switch (position) {
    case GK: return "GK";
    case DF: return "DF";
    case MF: return "MF";
    case FW: return "FW";
    }
    return "?";
}

Player* getPlayerById(int playerId)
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
    PlayerProfile profile = { 0 };
    profile.id = -1;

    const Player* player = getPlayerById(playerId);
    if (player == NULL)
        return profile;

    const Team* team = getTeamById(player->teamId);

    profile.id = player->id;
    snprintf(profile.name, sizeof profile.name, "%s", player->name);
    snprintf(profile.teamName, sizeof profile.teamName, "%s",
        team != NULL ? team->name : "Unknown");
    profile.position = player->position;
    profile.number = player->number;
    profile.goals = player->goals;
    profile.assists = player->assists;
    profile.minutes = player->minutes;
    profile.matches = getPlayerMatchesCount(playerId);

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

/* teams.c - teams page + the players of one team.  Owner: member 3 */
#include <stdio.h>
#include <string.h>

#include "teams.h"
#include "../4-players/players.h"

void getTeamsNames(const char* names[])//Elmeshad
{
    for (int i = 0; i < teams.count; i++) {
        names[i] = teams.items[i].name;
    }
}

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

static void sortPlayersByNumber(PlayerList* list)
{
    int i, j;
    Player temp;

    for (i = 0; i < list->count - 1; i++) {
        for (j = 0; j < list->count - 1 - i; j++) {
            if (list->items[j].number > list->items[j + 1].number) {
                temp = list->items[j];
                list->items[j] = list->items[j + 1];
                list->items[j + 1] = temp;
            }
        }
    }
}

Team* addTeam(const char* name, const char* city, const char* stadium)
{
    Team* team;
    int i;

    if (name == NULL || name[0] == '\0' || teams.count >= MAX_TEAMS) {
        return NULL;
    }
    for (i = 0; i < teams.count; i++) {
        if (strcmp(teams.items[i].name, name) == 0) {
            return NULL;
        }
    }

    team = &teams.items[teams.count];
    team->id = generateId(L_TEAMS);
    snprintf(team->name, MAX_NAME, "%s", name);
    snprintf(team->city, MAX_NAME, "%s", city != NULL ? city : "");
    snprintf(team->stadium, MAX_NAME, "%s", stadium != NULL ? stadium : "");
    teams.count++;
    return team;
}

TeamList getAllTeams(void)
{
    return teams;
}

Team* getTeamById(int teamId)
{
    int i;

    for (i = 0; i < teams.count; i++) {
        if (teams.items[i].id == teamId) {
            return &teams.items[i];
        }
    }
    return NULL;
}

bool deleteTeam(int teamId)
{
    int i, j;

    if (getTeamById(teamId) == NULL) {
        return false;
    }

    for (i = players.count - 1; i >= 0; i--) {
        if (players.items[i].teamId == teamId) {
            deletePlayer(players.items[i].id);
        }
    }

    for (i = matches.count - 1; i >= 0; i--) {
        if (matches.items[i].homeTeamId == teamId
            || matches.items[i].awayTeamId == teamId) {
            for (j = i; j < matches.count - 1; j++) {
                matches.items[j] = matches.items[j + 1];
                matches.items[j].id--;
            }
            matches.count--;
        }
    }

    for (i = 0; i < teams.count; i++) {
        if (teams.items[i].id == teamId) {
            for (j = i; j < teams.count - 1; j++) {
                teams.items[j] = teams.items[j + 1];
                teams.items[j].id--;
            }
            teams.count--;
            return true;
        }
    }
    return false;
}

void printTeams(void)
{
    int i;

    if (teams.count == 0) {
        printf("No teams yet.\n");
        return;
    }
    printf("%-4s %-22s %-14s %-24s %s\n",
        "ID", "Name", "City", "Stadium", "Players");
    for (i = 0; i < teams.count; i++) {
        printf("%-4d %-22s %-14s %-24s %d\n", teams.items[i].id,
            teams.items[i].name, teams.items[i].city,
            teams.items[i].stadium, countTeamPlayers(teams.items[i].id));
    }
}

PlayerList getPlayersByTeam(int teamId)
{
    PlayerList list;
    int i;

    list.count = 0;
    for (i = 0; i < players.count; i++) {
        if (players.items[i].teamId == teamId && list.count < MAX_PLAYERS) {
            list.items[list.count] = players.items[i];
            list.count++;
        }
    }
    return list;
}

void printTeamPlayers(int teamId)
{
    PlayerList list;
    Team* team;
    int i;

    team = getTeamById(teamId);
    if (team == NULL) {
        printf("Team not found.\n");
        return;
    }

    list = getPlayersByTeam(teamId);
    printf("Players of %s:\n", team->name);
    if (list.count == 0) {
        printf("  (no players)\n");
        return;
    }

    sortPlayersByNumber(&list);

    printf("  %-4s %-22s %-4s %-4s %s\n", "ID", "Name", "No", "Pos", "Goals");
    for (i = 0; i < list.count; i++) {
        printf("  %-4d %-22s %-4d %-4s %d\n", list.items[i].id,
            list.items[i].name, list.items[i].number,
            positionName(list.items[i].position), list.items[i].goals);
    }
}

int countTeamPlayers(int teamId)
{
    int i, count = 0;

    for (i = 0; i < players.count; i++) {
        if (players.items[i].teamId == teamId) {
            count++;
        }
    }
    return count;
}
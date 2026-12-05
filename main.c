/* main.c - program entry point, global lists, main menu loop.  Owner: member 1 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "1-common-league/common.h"
#include "10-menu/menu.h"
#include "2-storage/storage.h"
#include "3-teams/teams.h"
#include "4-players/players.h"
#include "5-matches/matches.h"
#include "6-records/records.h"
#include "7-minutes/minutes.h"
#include "8-profile/profile.h"
#include "9-stats/stats.h"
#include "1-common-league/league.h"

/* ---------- the 3 global lists (declared extern in common.h) ---------- */
TeamList   teams;
PlayerList players;
MatchList  matches;

/* ---------- generateId: last id + 1, or 1 if the list is empty ---------- */
int generateId(ListKind list)
{
    switch (list) {
    case L_TEAMS:
        return teams.count == 0 ? 1 : teams.items[teams.count - 1].id + 1;
    case L_PLAYERS:
        return players.count == 0 ? 1 : players.items[players.count - 1].id + 1;
    case L_MATCHES:
        return matches.count == 0 ? 1 : matches.items[matches.count - 1].id + 1;
    }
    return 1;
}

/* ---------- small input helpers (fgets based, no scanf) ---------- */
static int readInt(const char *prompt)
{
    char line[64];
    printf("%s", prompt);
    if (fgets(line, sizeof line, stdin) == NULL) {
        exit(0);   /* end of input: quit instead of looping on the menu forever */
    }
    return atoi(line);
}

static void readText(const char *prompt, char *out, int size)
{
    printf("%s", prompt);
    if (fgets(out, size, stdin) == NULL) {
        out[0] = '\0';
        return;
    }
    if (strchr(out, '\n') == NULL) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* drop the rest of an over-long line so it cannot leak into the next read */
        }
    }
    out[strcspn(out, "\n")] = '\0';
}

/* ---------- sub menus ---------- */
static void teamsMenu(void)
{
    int choice;
    printf("\n-- Teams --\n");
    printf("1) List teams\n2) Add team\n3) Show team players\n0) Back\n");
    choice = readInt("Choice: ");
    if (choice == 1) {
        printTeams();
    } else if (choice == 2) {
        char name[MAX_NAME], city[MAX_NAME], stadium[MAX_NAME];
        readText("Team name: ", name, sizeof name);
        readText("City: ", city, sizeof city);
        readText("Stadium: ", stadium, sizeof stadium);
        if (addTeam(name, city, stadium) == NULL) {
            printf("Could not add team (name taken or list full).\n");
        } else {
            printf("Team added.\n");
            saveData();
        }
    } else if (choice == 3) {
        int teamId;
        printTeams();
        teamId = readInt("Team id: ");
        if (getTeamById(teamId) == NULL) {
            printf("Team not found.\n");
        } else {
            printTeamPlayers(teamId);
            printf("Players in team: %d\n", countTeamPlayers(teamId));
        }
    }
}

static void playersMenu(void)
{
    int choice;
    printf("\n-- Players --\n");
    printf("1) Add player\n2) Edit player\n3) Delete player\n"
           "4) Player profile\n0) Back\n");
    choice = readInt("Choice: ");
    if (choice == 1 || choice == 2) {
        char name[MAX_NAME];
        int playerId = 0, number, position, teamId;
        if (choice == 2) {
            playerId = readInt("Player id: ");
        }
        readText("Player name: ", name, sizeof name);
        number   = readInt("Shirt number (1-99): ");
        position = readInt("Position (0=GK 1=DF 2=MF 3=FW): ");
        printTeams();
        teamId   = readInt("Team id: ");
        if (!isValidNumber(number, 1, 99) || !isValidNumber(position, 0, 3)) {
            printf("Invalid number or position.\n");
        } else if (getTeamById(teamId) == NULL) {
            printf("Team not found.\n");
        } else if (choice == 1) {
            if (isNumberTaken(teamId, number)
                || addPlayer(name, number, (Position)position, teamId) == NULL) {
                printf("Could not add player (number taken or squad full).\n");
            } else {
                printf("Player added.\n");
                saveData();
            }
        } else {
            if (updatePlayer(playerId, name, number,
                             (Position)position, teamId)) {
                printf("Player updated.\n");
                saveData();
            } else {
                printf("Could not update player.\n");
            }
        }
    } else if (choice == 3) {
        int playerId = readInt("Player id: ");
        if (deletePlayer(playerId)) {
            printf("Player deleted.\n");
            saveData();
        } else {
            printf("Player not found.\n");
        }
    } else if (choice == 4) {
        int playerId = readInt("Player id: ");
        if (getPlayerById(playerId) == NULL) {
            printf("Player not found.\n");
        } else {
            printPlayerProfile(playerId);
        }
    }
}

static void matchesMenu(void)
{
    int choice;
    printf("\n-- Matches --\n");
    printf("1) List matches\n2) Add match\n3) Save result\n"
           "4) Add player stats to a match\n0) Back\n");
    choice = readInt("Choice: ");
    if (choice == 1) {
        printMatches();
    } else if (choice == 2) {
        char date[DATE_LEN];
        int homeId, awayId;
        printTeams();
        homeId = readInt("Home team id: ");
        awayId = readInt("Away team id: ");
        readText("Date (YYYY-MM-DD): ", date, sizeof date);
        if (addMatch(homeId, awayId, date) == NULL) {
            printf("Could not add match (teams must exist and differ).\n");
        } else {
            printf("Match added.\n");
            saveData();
        }
    } else if (choice == 3) {
        int matchId, homeScore, awayScore;
        printMatches();
        matchId   = readInt("Match id: ");
        homeScore = readInt("Home score: ");
        awayScore = readInt("Away score: ");
        if (setMatchResult(matchId, homeScore, awayScore)) {
            printf("Result saved: %s\n", getMatchResult(matchId));
            saveData();
        } else {
            printf("Could not save result.\n");
        }
    } else if (choice == 4) {
        int matchId, playerId, goals, assists, minutes;
        matchId  = readInt("Match id: ");
        playerId = readInt("Player id: ");
        if (addPlayerRecord(matchId, playerId) == NULL) {
            printf("Could not create the record.\n");
            return;
        }
        goals   = readInt("Goals: ");
        assists = readInt("Assists: ");
        minutes = readInt("Minutes (0-90): ");
        if (!recordGoals(matchId, playerId, goals)
            || !recordAssists(matchId, playerId, assists)
            || !setMinutes(matchId, playerId, minutes)) {
            printf("Some values were rejected.\n");
        } else {
            printf("Player stats saved.\n");
        }
        saveData();
    }
}

static void searchMenu(void)
{
    char text[MAX_NAME];
    PlayerList foundPlayers;
    TeamList   foundTeams;
    int i;

    readText("Search text: ", text, sizeof text);
    foundTeams = searchTeamByName(text);
    printf("Teams found: %d\n", foundTeams.count);
    for (i = 0; i < foundTeams.count; i++) {
        printf("  [%d] %s (%s)\n", foundTeams.items[i].id,
               foundTeams.items[i].name, foundTeams.items[i].city);
    }
    foundPlayers = searchPlayerByName(text);
    printf("Players found: %d\n", foundPlayers.count);
    for (i = 0; i < foundPlayers.count; i++) {
        printf("  [%d] %s (#%d)\n", foundPlayers.items[i].id,
               foundPlayers.items[i].name, foundPlayers.items[i].number);
    }
}

/* ---------- main ---------- */
int main(void)
{
    int choice;

    /* Load saved data, or initialize the sample data on first run. */
    teams.count   = 0;
    players.count = 0;
    matches.count = 0;
    if (!loadData()) {
        loadSampleData();
    }

    do {
        showMainMenu();
        choice = readInt("Choice: ");
        if (!isValidNumber(choice, 0, 6)) {
            printf("Please enter a number from 0 to 6.\n");
            continue;
        }
        switch (choice) {
        case MENU_TEAMS:   teamsMenu();               break;
        case MENU_PLAYERS: playersMenu();             break;
        case MENU_MATCHES: matchesMenu();             break;
        case MENU_SCORERS: printTopScorers(TOP_DEFAULT); break;
        case MENU_TABLE:   showLeagueTableMenu();     break;
        case MENU_SEARCH:  searchMenu();              break;
        case MENU_EXIT:    printf("Goodbye!\n");      break;
        }
    } while (choice != MENU_EXIT);

    return 0;
}

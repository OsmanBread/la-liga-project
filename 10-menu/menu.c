
#include "../3-teams/teams.h"
#include "../4-players/players.h"
#include "../5-matches/matches.h"
#include "../6-records/records.h"
#include "../7-minutes/minutes.h"
#include "../8-profile/profile.h"
#include "helper.h"
#include "menu.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

static bool validDate(char *date);
void handleIntegarInput(const char *prompt, int *out, int min, int max);


/* ---------- Main Menu ---------- */

void showMainMenu(void){
    showHomePage();
    printf("1) Team Menu\n2) Player Menu\n3) Match Menu\n"
           "4) Show Top Scorers\n5) Show League Table\n"
           "6) Search\n0) Back\n");
}

void showHomePage(void){
    printf("================================================================\n");
    printf("%15s %s %15s\n\n\n","", "La Liga", "");
    printf("Latest Matches:\n");
    Match **latestMatches = getLatestMatches(MAIN_MENU_MATCHES_COUNT);
    for (int i = 0; i < MAIN_MENU_MATCHES_COUNT; i++)
        if (latestMatches[i]->played)
            printf("%15s %15s vs %15s %d-%d\n", latestMatches[i]->date, 
                getTeamById(latestMatches[i]->homeTeamId)->name,
                getTeamById(latestMatches[i]->awayTeamId)->name,
                latestMatches[i]->homeScore, latestMatches[i]->awayScore);
        else
            printf("%15s %15s vs %15s %s\n", latestMatches[i]->date, 
                getTeamById(latestMatches[i]->homeTeamId)->name,
                getTeamById(latestMatches[i]->awayTeamId)->name,
                "_-_");
    printf("================================================================\n");
}


/* ---------- Sub Menus ---------- */

static void listTeamsMenuFunction(void){
    printTeams();
}
static void addTeamMenuFunction(void){
    char name[MAX_NAME], city[MAX_NAME], stadium[MAX_NAME];
    handleStringInput("Team name: ", name, sizeof name);
    handleStringInput("City: ", city, sizeof city);
    handleStringInput("Stadium: ", stadium, sizeof stadium);
    if (addTeam(name, city, stadium) == NULL) {
        printf("Could not add team (name taken or list full).\n");
    } else {
        printf("Team added.\n");
        saveData();
    }
}
static void showTeamPlayersMenuFunction(void){
    int teamId;
    printTeams();
    handleIntegarInput("Team id: ", &teamId, INT_MIN , INT_MAX);
    if (getTeamById(teamId) == NULL) {
        printf("Team not found.\n");
    } else {
        printTeamPlayers(teamId);
        printf("Players in team: %d\n", countTeamPlayers(teamId));
    }
}

void teamsMenu(void){

    int choice = -1;

    while(choice != 0){
        printf("\n---------------- Teams ------------------\n");
        printf("1) List teams\n2) Add team\n3) Show team players\n0) Back\n");

        handleIntegarInput("Enter Choice: ", &choice, 0, 3);
        switch (choice){
            case 1: listTeamsMenuFunction(); break;
            case 2: addTeamMenuFunction(); break;
            case 3: showTeamPlayersMenuFunction(); break;
       }
    }
  
}

static void addPlayerMenuFunction(bool edit){
    char name[MAX_NAME];
    int playerId = 0, number, position, teamId;
    if (edit) 
        handleIntegarInput("Player id: ", &playerId, INT_MIN, INT_MAX);
    
    handleStringInput("Player name: ", name, sizeof(name));
    handleIntegarInput("Position (0=GK 1=DF 2=MF 3=FW): ", &position, 0, 3);
    printTeams();
    
    
    handleIntegarInput("Team id: ", &teamId, INT_MIN, INT_MAX);
    while (getTeamById(teamId) == NULL){
        printf("Team id not found.\n");
        handleIntegarInput("Team id: ", &teamId, INT_MIN, INT_MAX);
    }

    handleIntegarInput("Shirt number (1-99): ", &number, 1, 99);
    while(isNumberTaken(teamId, number)){
        printf("Another player has this number already");
        handleIntegarInput("Shirt number (1-99): ", &number, 1, 99);
    }

    
    if (!edit) {
        if (addPlayer(name, number, (Position)position, teamId) == NULL) 
            printf("Could not add player.\n");
        else {
            printf("Player added.\n");
            saveData();
        }
    }
    else {
        if (updatePlayer(playerId, name, number,(Position)position, teamId)) {
            printf("Player updated.\n");
            saveData();
        } else {
            printf("Could not update player.\n");
        }
    }
}
static void deletePlayerMenuFunction(void){
    int playerId; 
    handleIntegarInput("Player id: ", &playerId, INT_MIN, INT_MAX);
    if (deletePlayer(playerId)) {
        printf("Player deleted.\n");
        saveData();
    } 
    else 
        printf("Player not found.\n");
}
static void showPlayerProfileMenuFunction(void){
    int playerId; 
    handleIntegarInput("Player id: ", &playerId, INT_MIN, INT_MAX);
    if (getPlayerById(playerId) == NULL) {
        printf("Player not found.\n");
    } else {
        printPlayerProfile(playerId);
    }
}

void playersMenu(void){

    int choice;
    
    while(choice != -1){

        printf("\n------------ Players -------------\n");
        printf("1) Add player\n2) Edit player\n3) Delete player\n"
           "4) Player profile\n0) Back\n");

        handleIntegarInput("Enter Choice: ", &choice, 0, 4);
        switch (choice){
            case 1: addPlayerMenuFunction(false); break;
            case 2: addPlayerMenuFunction(true); break;
            case 3: deletePlayerMenuFunction(); break;
            case 4: showPlayerProfileMenuFunction(); break;
       }
    }

}

static void listMatchesMenuFunction(void){
    printMatches();
}
static void addMatchesMenuFunction(void){
    char date[DATE_LEN];
    int homeId, awayId;
    printTeams();
    handleIntegarInput("Home team id: ", &homeId, INT_MIN, INT_MAX);
    handleIntegarInput("Away team id: ", &awayId, INT_MIN, INT_MAX);
    
    handleStringInput("Date (YYYY-MM-DD): ", date, sizeof(date));
    while(!validDate(date)){
        printf("Wrong date format.");
        handleStringInput("Date (YYYY-MM-DD): ", date, sizeof(date));
    }
    if (addMatch(homeId, awayId, date) == NULL) 
        printf("Could not add match (teams must exist and differ).\n");
    else {
        printf("Match added.\n");
        saveData();
    }
}
static void saveResultMenuFunction(void){
    int matchId, homeScore, awayScore;
    printMatches();
    handleIntegarInput("Match id: ", &matchId, INT_MIN, INT_MAX);
    handleIntegarInput("Home score: ", &homeScore, 0, 149);
    handleIntegarInput("Away score: ", &awayScore, 0, 149);
    if (setMatchResult(matchId, homeScore, awayScore)) {
        printf("Result saved: %s\n", getMatchResult(matchId));
        saveData();
    } 
    else 
        printf("Could not save result.\n");
}
static void addPlayerToMatchMenuFunction(void){
    int matchId, playerId, goals, assists, minutes;
    handleIntegarInput("Match id: ", &matchId, INT_MIN, INT_MAX);
    handleIntegarInput("Player id: ", &playerId, INT_MIN, INT_MAX);
    if (addPlayerRecord(matchId, playerId) == NULL) {
        printf("Could not create the record.\n");
        return;
    }
    handleIntegarInput("Goals: ", &goals, 0, 24);
    handleIntegarInput("Assists: ", &assists, 0, 24);
    handleIntegarInput("Minutes (0-90): ", &minutes, 0, 90);
    
    if (!recordGoals(matchId, playerId, goals)
        || !recordAssists(matchId, playerId, assists)
        || !setMinutes(matchId, playerId, minutes)) {
        printf("Some values were rejected.\n");
    } else {
        printf("Player stats saved.\n");
    }
    saveData();
}

void matchesMenu(void){

    int choice = -1;
    while(choice != 0){

        printf("\n------------ Matches --------------\n");
        printf("1) List matches\n2) Add match\n3) Save result\n"
            "4) Add player stats to a match\n0) Back\n");

        handleIntegarInput("Enter Choice: ", &choice, 0, 4);
        switch (choice){
            case 1: listMatchesMenuFunction(); break;
            case 2: addMatchesMenuFunction(); break;
            case 3: saveResultMenuFunction(); break;
            case 4: addPlayerToMatchMenuFunction(); break;
       }
    }
}

/* ---------- Search function  ---------- */


void search(void)
{
    char text[MAX_NAME];
    Player **foundPlayers;
    Team   **foundTeams;
    int playerCount, teamCount;
    int i;

    handleStringInput("Search text: ", text, sizeof text);

    foundTeams = searchTeamByName(text, &teamCount);
    printf("Teams found: %d\n", teamCount);
    for (i = 0; i < teamCount; i++) {
        printf("  [%d] %s (%s)\n", foundTeams[i]->id,
            foundTeams[i]->name, foundTeams[i]->city);
    }
    free(foundTeams);
    
    foundPlayers = searchPlayerByName(text, &playerCount);
    printf("Players found: %d\n", playerCount);
    for (i = 0; i < playerCount; i++) {
        printf("  [%d] %s (#%d)\n", foundPlayers[i]->id,
            foundPlayers[i]->name, foundPlayers[i]->number);
    }
    free(foundPlayers);
}

/* ---------- helpers for handling inputs ---------- */


void handleIntegarInput(const char *prompt, int *out, int min, int max){
    while (!readInt(prompt, out) || isValidNumber(*out, min, max))
        printf("Invalid input. Try again.\n");
}

static void handleStringInput(const char *prompt, char *out, size_t size){

    while (!readText(prompt, out, size))
        printf("Invalid input. Try again.\n");
}

static bool validDate(char *date){
    if (strlen(date) != 10)
        return false;
    // 2313-31-13
    // 0123456789
    if (date[4] != '-' || date[7] != '-')
        return false;
    if (!(date[0] >= '1' && date[0] <= '2'))
        return false;
    if (!(date[1] >= '0' && date[1] <= '9'))
        return false;
    if (!(date[2] >= '0' && date[2] <= '9'))
        return false;
    if (!(date[3] >= '0' && date[3] <= '9'))
        return false;
    if (!(date[5] >= '0' && date[5] <= '1'))
        return false;
    if (!(date[6] >= '0' && date[6] <= '9'))
        return false;
    if (!(date[8] >= '0' && date[8] <= '3'))
        return false;
    if (!(date[9] >= '0' && date[9] <= '9'))
        return false;
    
    return true;

}

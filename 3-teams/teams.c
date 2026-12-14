// by yosrii

#include <stdio.h>
#include <string.h>
#include "teams.h"
#include "../4-players/players.h"   /* عشان deletePlayer بتاعة الجزء #4 */

Team *getTeamById(int teamId)
{
    for (int i = 0; i < teams.count; i++) {
        if (teams.items[i].id == teamId) {
            return &teams.items[i];
        }
    }
    return NULL;
}

Team *addTeam(const char *name, const char *city, const char *stadium)
{
    if (teams.count >= MAX_TEAMS) {
        return NULL;   /* القائمة مليانة */
    }

 
    for (int i = 0; i < teams.count; i++) {
        if (strcmp(teams.items[i].name, name) == 0) {
            return NULL;   /* الاسم موجود قبل كده */
        }
    }

    Team *newTeam = &teams.items[teams.count];
    newTeam->id = generateId(L_TEAMS);
    strncpy(newTeam->name, name, MAX_NAME - 1);
    newTeam->name[MAX_NAME - 1] = '\0';
    strncpy(newTeam->city, city, MAX_NAME - 1);
    newTeam->city[MAX_NAME - 1] = '\0';
    strncpy(newTeam->stadium, stadium, MAX_NAME - 1);
    newTeam->stadium[MAX_NAME - 1] = '\0';

    teams.count++;
    return newTeam;
}


int getAllTeams(Team result[])
{
    for (int i = 0; i < teams.count; i++) {
        result[i] = teams.items[i];
    }
    return teams.count;
}


void printTeams(void)
{
    if (teams.count == 0) {
        printf("No teams yet.\n");
        return;
    }

    printf("%-5s %-25s %-20s %-25s\n", "ID", "Team", "City", "Stadium");
    printf("---------------------------------------------------------------------------\n");
    for (int i = 0; i < teams.count; i++) {
        printf("%-5d %-25s %-20s %-25s\n",
               teams.items[i].id, teams.items[i].name,
               teams.items[i].city, teams.items[i].stadium);
    }
}


int getPlayersByTeam(int teamId, Player result[])
{
    int count = 0;
    for (int i = 0; i < players.count; i++) {
        if (players.items[i].teamId == teamId) {
            result[count] = players.items[i];
            count++;
        }
    }
    return count;
}


int countTeamPlayers(int teamId)
{
    int count = 0;
    for (int i = 0; i < players.count; i++) {
        if (players.items[i].teamId == teamId) {
            count++;
        }
    }
    return count;
}


bool deleteTeam(int teamId)
{
    if (getTeamById(teamId) == NULL) {
        return false;  
    }

   
    Player teamPlayers[MAX_PLAYERS];
    int n = getPlayersByTeam(teamId, teamPlayers);
    for (int i = 0; i < n; i++) {
        deletePlayer(teamPlayers[i].id);
    }

    for (int i = 0; i < teams.count; i++) {
        if (teams.items[i].id == teamId) {
            for (int j = i; j < teams.count - 1; j++) {
                teams.items[j] = teams.items[j + 1];
            }
            teams.count--;
            return true;
        }
    }
    return false;
}


const char *positionName(Position position)
{
    static const char *names[] = { "GK", "DF", "MF", "FW" };
    if (position < GK || position > FW) {
        return "?";
    }
    return names[position];
}


void sortPlayersByNumber(Player arr[], int count)
{
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (arr[j].number > arr[j + 1].number) {
                /* تبديل اللاعبين اللي جنب بعض */
                Player temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}


void printTeamPlayers(int teamId)
{
    Team *team = getTeamById(teamId);
    if (team == NULL) {
        printf("Team not found.\n");
        return;
    }

    printf("Players of %s:\n", team->name);

    Player result[MAX_PLAYERS];
    int count = getPlayersByTeam(teamId, result);

    if (count == 0) {
        printf("No players in this team yet.\n");
        return;
    }

 
    sortPlayersByNumber(result, count);

    printf("%-5s %-25s %-8s %-15s\n", "ID", "Name", "Number", "Position");
    printf("------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-5d %-25s %-8d %-15s\n",
               result[i].id, result[i].name, result[i].number,
               positionName(result[i].position));
    }
    printf("Total: %d player(s)\n", count);
}

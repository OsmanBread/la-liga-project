/* stats.c - sorting and the top-n lists.  Owner: member 9 */
#include <stdio.h>
#include <stdlib.h>

#include "stats.h"
#include "../3-teams/teams.h"

/* ---------- insertion sort, high to low, keeps equal players in order ---------- */
static PlayerList sortBy(PlayerList list, bool byGoals, bool byAssists)
{
    PlayerList sorted;
    Player item;
    int i, j, value, itemValue;

    sorted.count = 0;
    for (i = 0; i < list.count && i < MAX_PLAYERS; i++) {
        item = list.items[i];
        if (byGoals) {
            itemValue = item.goals;
        } else if (byAssists) {
            itemValue = item.assists;
        } else {
            itemValue = item.minutes;
        }

        j = sorted.count;
        while (j > 0) {
            Player *before = &sorted.items[j - 1];
            if (byGoals) {
                value = before->goals;
            } else if (byAssists) {
                value = before->assists;
            } else {
                value = before->minutes;
            }
            if (value >= itemValue) {
                break;
            }
            sorted.items[j] = sorted.items[j - 1];
            j--;
        }
        sorted.items[j] = item;
        sorted.count++;
    }
    return sorted;
}

/* ---------- sortPlayersByGoals: high -> low ---------- */
PlayerList sortPlayersByGoals(PlayerList playersList)
{
    return sortBy(playersList, true, false);
}

/* ---------- sortPlayersByAssists: high -> low ---------- */
PlayerList sortPlayersByAssists(PlayerList playersList)
{
    return sortBy(playersList, false, true);
}

/* ---------- sortPlayersByMinutes: high -> low ---------- */
PlayerList sortPlayersByMinutes(PlayerList playersList)
{
    return sortBy(playersList, false, false);
}

/* ---------- cut the sorted list down to n players ---------- */
static PlayerList firstN(PlayerList list, int n)
{
    PlayerList result;

    result.count = 0;
    if (n <= 0) {
        return result;
    }
    if (n > list.count) {
        n = list.count;
    }
    while (result.count < n) {
        result.items[result.count] = list.items[result.count];
        result.count++;
    }
    return result;
}

/* ---------- getTopScorers ---------- */
PlayerList getTopScorers(int n)
{
    return firstN(sortPlayersByGoals(players), n);
}

/* ---------- getTopAssists ---------- */
PlayerList getTopAssists(int n)
{
    return firstN(sortPlayersByAssists(players), n);
}

/* ---------- getMostMinutes ---------- */
PlayerList getMostMinutes(int n)
{
    return firstN(sortPlayersByMinutes(players), n);
}

/* ---------- printTopScorers: the scorers table ---------- */
void printTopScorers(int n)
{
    PlayerList list = getTopScorers(n);
    int i;

    if (list.count == 0) {
        printf("No players yet.\n");
        return;
    }

    printf("Top scorers\n");
    printf("%-4s %-24s %-16s %3s %3s %5s\n",
           "#", "Player", "Team", "G", "A", "Min");
    for (i = 0; i < list.count; i++) {
        Team *team = getTeamById(list.items[i].teamId);
        printf("%-4d %-24s %-16s %3d %3d %5d\n", i + 1, list.items[i].name,
               team != NULL ? team->name : "?", list.items[i].goals,
               list.items[i].assists, list.items[i].minutes);
    }
    system("pause");
}

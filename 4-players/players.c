/* players.c - add / edit / delete a player.  Owner: member 4 */
#include <string.h>
#include "players.h"

static bool teamExists(int teamId)
{
    for (int i = 0; i < teams.count; i++)
        if (teams.items[i].id == teamId)
            return true;
    return false;
}

static bool validInput(const char *name, int number, Position position, int teamId)
{
    return name != NULL && name[0] != '\0'
        && number >= 1 && number <= 99
        && position >= GK && position <= FW
        && teamExists(teamId);
}

static int squadSize(int teamId)
{
    int n = 0;
    for (int i = 0; i < players.count; i++)
        if (players.items[i].teamId == teamId)
            n++;
    return n;
}

bool isNumberTaken(int teamId, int number)
{
    for (int i = 0; i < players.count; i++)
        if (players.items[i].teamId == teamId && players.items[i].number == number)
            return true;
    return false;
}

Player *addPlayer(const char *name, int number, Position position, int teamId)
{
    if (players.count >= MAX_PLAYERS)              return NULL;
    if (!validInput(name, number, position, teamId)) return NULL;
    if (squadSize(teamId) >= MAX_SQUAD)            return NULL;
    if (isNumberTaken(teamId, number))             return NULL;

    Player *p = &players.items[players.count];
    p->id = generateId(L_PLAYERS);
    strncpy(p->name, name, MAX_NAME - 1);
    p->name[MAX_NAME - 1] = '\0';
    p->number   = number;
    p->position = position;
    p->teamId   = teamId;
    p->goals    = 0;
    p->assists  = 0;
    p->minutes  = 0;

    players.count++;
    return p;
}

bool updatePlayer(int playerId, const char *name, int number, Position position, int teamId)
{
    for (int i = 0; i < players.count; i++) {
        Player *p = &players.items[i];
        if (p->id != playerId)
            continue;

        if (!validInput(name, number, position, teamId))
            return false;

        /* moving to another team: that team must have room */
        if (teamId != p->teamId && squadSize(teamId) >= MAX_SQUAD)
            return false;

        /* number only clashes if it changed and someone else has it */
        bool changed = (teamId != p->teamId || number != p->number);
        if (changed && isNumberTaken(teamId, number))
            return false;

        strncpy(p->name, name, MAX_NAME - 1);
        p->name[MAX_NAME - 1] = '\0';
        p->number   = number;
        p->position = position;
        p->teamId   = teamId;
        return true;
    }
    return false;   /* player not found */
}

bool deletePlayer(int playerId)
{
    for (int i = 0; i < players.count; i++) {
        if (players.items[i].id == playerId) {
            /* shift down to keep ids in order (generateId uses the last id) */
            for (int j = i; j < players.count - 1; j++)
                players.items[j] = players.items[j + 1];
            players.count--;
            return true;
        }
    }
    return false;
}

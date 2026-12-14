/* players.h - add / edit / delete a player.  Owner: member 4 */
#ifndef PLAYERS_H
#define PLAYERS_H

#include "../1-common-league/common.h"

Player *addPlayer(const char *name, int number,
                  Position position, int teamId);   /* NULL on error */
bool    updatePlayer(int playerId, const char *name, int number,
                     Position position, int teamId);
bool    deletePlayer(int playerId);
bool    isNumberTaken(int teamId, int number);
void    getPlayersNames(const char* names[]);//Elmeshad
#endif

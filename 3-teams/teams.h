/* teams.h - teams page + the players of one team.  Owner: member 3 */
#ifndef TEAMS_H
#define TEAMS_H

#include "../1-common-league/common.h"

Team     *addTeam(const char *name, const char *city,
                  const char *stadium);   /* NULL if name taken / full */
TeamList  getAllTeams(void);
Team     *getTeamById(int teamId);        /* NULL if not found */
bool      deleteTeam(int teamId);
void      printTeams(void);
void      getTeamsNames(const char* names[]);//Elmeshad

PlayerList getPlayersByTeam(int teamId);
void       printTeamPlayers(int teamId);
int        countTeamPlayers(int teamId);

#endif

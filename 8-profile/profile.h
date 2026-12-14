/* profile.h - player profile.  Owner: member 8 */
#ifndef PROFILE_H
#define PROFILE_H

#include "../1-common-league/common.h"

typedef struct {
    int      id;
    char     name[MAX_NAME];
    char     teamName[MAX_NAME];
    Position position;
    int      number;
    int      goals;
    int      assists;
    int      minutes;
    int      matches;
} PlayerProfile;

Player       *getPlayerById(int playerId);   /* NULL if not found */
int           getPlayerMatchesCount(int playerId);
PlayerProfile getPlayerProfile(int playerId);
void          printPlayerProfile(int playerId);

#endif

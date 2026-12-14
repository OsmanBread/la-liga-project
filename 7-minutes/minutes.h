/* minutes.h - minutes played.  Owner: member 7 */
#ifndef MINUTES_H
#define MINUTES_H

#include "../1-common-league/common.h"

#define MIN_MINUTES 0
#define MAX_MINUTES 90

bool setMinutes(int matchId, int playerId, int minutes);
bool isValidMinutes(int minutes);              /* 0..90 */
int  getMinutesInMatch(int matchId, int playerId);
int  getTotalMinutes(int playerId);

#endif

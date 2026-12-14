/* records.h - goals and assists of a player in a match.  Owner: member 6 */
#ifndef RECORDS_H
#define RECORDS_H

#include "../1-common-league/common.h"

PlayerRecord *addPlayerRecord(int matchId, int playerId);  /* zeros */
bool          recordGoals(int matchId, int playerId, int goals);
bool          recordAssists(int matchId, int playerId, int assists);
int           getPlayerGoals(int playerId);    /* total */
int           getPlayerAssists(int playerId);  /* total */

#endif

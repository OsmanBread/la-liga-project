/* matches.h - matches and results.  Owner: member 5 */
#ifndef MATCHES_H
#define MATCHES_H

#include "../1-common-league/common.h"

#define RESULT_HOME "Home Win"
#define RESULT_AWAY "Away Win"
#define RESULT_DRAW "Draw"

Match      *addMatch(int homeTeamId, int awayTeamId, const char *date);
bool        setMatchResult(int matchId, int homeScore, int awayScore);
                                        /* also sets played = true */
const char *getMatchResult(int matchId);   /* NULL if not played */
Match      *getMatchById(int matchId);     /* NULL if not found */
MatchList   getAllMatches(void);
void        printMatches(void);
void        getMatchs(const char* names[]);//Elmeshad

#endif

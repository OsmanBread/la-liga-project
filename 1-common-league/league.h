/* league.h - league table, part 11.  Owner: member 1 */
#ifndef LEAGUE_H
#define LEAGUE_H

#include "common.h"

#define MAX_FORM 10

typedef struct {
    int teamId;
    int played, won, drawn, lost;
    int goalsFor, goalsAgainst;
    int goalDiff;          /* goalsFor - goalsAgainst */
    int points;            /* win 3, draw 1, loss 0 */
} StandingRow;

typedef struct { StandingRow rows[MAX_TEAMS]; int count; } StandingList;
typedef struct { char items[MAX_FORM]; int count; } FormList;  /* 'W' 'D' 'L' */

StandingList calculateStandings(void);      /* played matches only */
StandingRow  getTeamStats(int teamId);      /* teamId = -1 if not found */
int          getTeamPoints(int teamId);
StandingList sortStandings(StandingList standingsList);
StandingList getLeagueTable(void);          /* calculate + sort */
int          getTeamPosition(int teamId);   /* 1..N, -1 if not found */
FormList     getTeamForm(int teamId, int n);/* oldest -> newest */
void         printLeagueTable(void);
void         printTeamStats(int teamId);
void         showLeagueTableMenu(void);

#endif

/* league.h - league table, part 11.  Owner: member 1 */
#ifndef LEAGUE_H
#define LEAGUE_H

#include "common.h"

#define MAX_FORM      10 
#define KEY_UP        72
#define KEY_DOWN      80
#define KEY_ENTER     13
#define KEY_BACKSPACE  8
#define MENU_BACK    (-1)

typedef struct {
    int teamId;
    int played, won, drawn, lost;
    int goalsFor, goalsAgainst;
    int goalDiff;         
    int points;           
} StandingRow;

typedef struct { StandingRow rows[MAX_TEAMS]; int count; } StandingList;
typedef struct { char items[MAX_FORM]; int count; } FormList;  /* 'W' 'D' 'L' */

int selectMenu(const char* title, const char* options[], int count);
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

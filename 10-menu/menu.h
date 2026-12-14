/* menu.h - main menu, search, input checks, tests.  Owner: member 10 */
#ifndef MENU_H
#define MENU_H

#include "../1-common-league/common.h"

/* 5 = League Table, 6 = Search (after the part 11 update) */
#define MENU_EXIT    0
#define MENU_TEAMS   1
#define MENU_PLAYERS 2
#define MENU_MATCHES 3
#define MENU_SCORERS 4
#define MENU_TABLE   5
#define MENU_SEARCH  6

void       showMainMenu(void);
void       handleMenuChoice(int choice);   /* isValidNumber(choice, 0, 6) */
void       showHomePage(void);             /* last results + quick links */
MatchList  getLatestMatches(int n);
PlayerList searchPlayerByName(const char *name);
TeamList   searchTeamByName(const char *name);
bool       isValidNumber(int value, int min, int max);
void       runAllTests(void);

#endif

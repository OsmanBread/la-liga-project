/* menu.h - main menu, search, input checks, tests.  Owner: member 10 */
#ifndef MENU_H
#define MENU_H

#include "../1-common-league/common.h"

#define MENU_EXIT    0
#define MENU_TEAMS   1
#define MENU_PLAYERS 2
#define MENU_MATCHES 3
#define MENU_SCORERS 4
#define MENU_TABLE   5
#define MENU_SEARCH  6

#define MAIN_MENU_MATCHES_COUNT 5

void showMainMenu(void);
void handleIntegarInput(const char *prompt, int *out, int min, int max);
void showHomePage(void);           
void teamsMenu(void);
void playersMenu(void);
void matchesMenu(void);
void search(void);

#endif


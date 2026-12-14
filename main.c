/* main.c - program entry point, global lists, main menu loop.  Owner: member 1 */

#include "1-common-league/common.h"
#include "10-menu/menu.h"
#include "2-storage/storage.h"
#include "9-stats/stats.h"
#include "1-common-league/league.h"

/* ---------- the 3 global lists (declared extern in common.h) ---------- */
TeamList   teams;
PlayerList players;
MatchList  matches;



/* ---------- main ---------- */
int main(void)
{
    int choice;

    /* Load saved data, or initialize the sample data on first run. */
    teams.count   = 0;
    players.count = 0;
    matches.count = 0;
    if (!loadData()) {
        loadSampleData();
    }

    do {
        showMainMenu();
        handleIntegarInput("Enter Choice: ", &choice, 0, 6);
        switch (choice) {
        case MENU_TEAMS:   teamsMenu();                  break;
        case MENU_PLAYERS: playersMenu();                break;
        case MENU_MATCHES: matchesMenu();                break;
        case MENU_SCORERS: printTopScorers(TOP_DEFAULT); break;
        case MENU_TABLE:   showLeagueTableMenu();        break;
        case MENU_SEARCH:  search();                     break;
        case MENU_EXIT:    printf("Goodbye!\n");         break;
        }
    } while (choice != MENU_EXIT);

    return 0;
}

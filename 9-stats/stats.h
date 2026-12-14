/* stats.h - sorting and the top-n lists.  Owner: member 9 */
#ifndef STATS_H
#define STATS_H

#include "../1-common-league/common.h"

#define TOP_DEFAULT 10

PlayerList sortPlayersByGoals(PlayerList playersList);    /* high -> low */
PlayerList sortPlayersByAssists(PlayerList playersList);
PlayerList sortPlayersByMinutes(PlayerList playersList);

PlayerList getTopScorers(int n);
PlayerList getTopAssists(int n);
PlayerList getMostMinutes(int n);
void       printTopScorers(int n);

#endif

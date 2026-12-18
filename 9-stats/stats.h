/* stats.h - sorting and the top-n lists.  Owner: member 9 */
#ifndef STATS_H
#define STATS_H

#include "../1-common-league/common.h"

#define TOP_DEFAULT 10

/* ---------- sorting (high -> low, returns a sorted COPY, original untouched) ----------
 * Ties are broken by a secondary statistic, then by the original order
 * (the sort is stable), so the result is always deterministic.            */
PlayerList sortPlayersByGoals(PlayerList playersList);
PlayerList sortPlayersByAssists(PlayerList playersList);
PlayerList sortPlayersByMinutes(PlayerList playersList);

/* ---------- top-n lists (n <= 0 gives an empty list, n > count gives all) ---------- */
PlayerList getTopScorers(int n);
PlayerList getTopAssists(int n);
PlayerList getMostMinutes(int n);

/* ---------- printing (tied players share the same rank: 1, 2, 2, 4 ...) ---------- */
void printTopScorers(int n);
void printTopAssists(int n);
void printTopMinutes(int n);

#endif

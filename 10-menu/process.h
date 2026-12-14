#ifndef PROCESS_H
#define PROCESS_H

#include "../1-common-league/common.h"


Match  **getLatestMatches(int n);
Player **searchPlayerByName(const char *name, int *count);
Team   **searchTeamByName(const char *name, int *count);
void     runAllTests(void);

#endif
/* storage.h - sample data and file save/load.  Owner: member 2 */
#ifndef STORAGE_H
#define STORAGE_H

#include "../1-common-league/common.h"

#define DATA_FILE "liga.dat"

void loadSampleData(void);   /* 2-3 teams + players + 1-2 matches */
void saveData(void);         /* persist the current lists */
bool loadData(void);         /* false if no saved data could be loaded */
void clearAllData(void);     /* resets the 3 lists */

#endif

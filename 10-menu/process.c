#include "process.h"
#include "../1-common-league/common.h"
#include <stdlib.h>
#include <stdio.h>

static int matchCompare(const void *a, const void *b){
    const Match *match1 = *(const Match **)a;
    const Match *match2 = *(const Match **)b;
    return -strcmp(match1->date, match2->date);
}

Match **getLatestMatches(int n){
    if (matches.count < n || n <= 0)
        return NULL;

    Match **lastestMatches = malloc( n * sizeof(*lastestMatches));
    if (lastestMatches == NULL){
        printf("Malloc Failed at %s\n", __FILE__);
        exit(1);
    }

    int minDateMatchIndex = -1;
    for (int i = 0; i < n; i++){
        lastestMatches[i] = &matches.items[i];
        if (minDateMatchIndex == -1)
            minDateMatchIndex = i;
        else{
            if (strcmp(matches.items[i].date, lastestMatches[minDateMatchIndex]->date) <= 0)
                minDateMatchIndex = i;
        }
    }
    for (int i = n; i < matches.count; i++){
        if (strcmp(matches.items[i].date, lastestMatches[minDateMatchIndex]->date) > 0){
            lastestMatches[minDateMatchIndex] = &matches.items[i]; 
            for (int j = 0; j < n; j++){
                if (strcmp(lastestMatches[j]->date, lastestMatches[minDateMatchIndex]->date) < 0)
                    minDateMatchIndex = j;
            }
        }
    }
    
    qsort(lastestMatches, n, sizeof(lastestMatches[0]), matchCompare);

    return lastestMatches;
}

Player **searchPlayerByName(const char *name, int *count){
    *count = 0;
    int maxSize = 1;
    Player **playersFound = malloc( maxSize * sizeof(*playersFound));
    if (playersFound == NULL){
        printf("Malloc Failed at %s\n", __FILE__);
        exit(1);
    }

    for (int i = 0; i < players.count; i++)
        if (strstr(players.items[i].name, name) != NULL){
            if (*count >= maxSize){
                maxSize *= 2;
                Player **temp = realloc(playersFound, maxSize * sizeof(*playersFound));
                if (temp == NULL){
                    printf("Malloc Failed at %s\n", __FILE__);
                    free(playersFound);
                    exit(1);
                }
                playersFound = temp;
            }
            playersFound[*count] = &players.items[i];
            (*count)++;
        }
    if (*count == 0){
        free(playersFound);
        return NULL;
    }
    return playersFound;
}

Team   **searchTeamByName(const char *name, int *count){
    *count = 0;
    int maxSize = 1;
    Team **teamsFound = malloc( maxSize * sizeof(*teamsFound));
    if (teamsFound == NULL){
        printf("Malloc Failed at %s\n", __FILE__);
        exit(1);
    }

    for (int i = 0; i < teams.count; i++)
        if (strstr(teams.items[i].name, name) != NULL){
            if (*count >= maxSize){
                maxSize *= 2;
                Team **temp = realloc(teamsFound, maxSize * sizeof(*teamsFound));
                if (temp == NULL){
                    printf("Malloc Failed at %s\n", __FILE__);
                    free(teamsFound);
                    exit(1);
                }
                teamsFound = temp;
            }
            teamsFound[*count] = &teams.items[i];
            (*count)++;
        }
    if (*count == 0){
        free(teamsFound);
        return NULL;
    }
    return teamsFound;
}

void       runAllTests(void);

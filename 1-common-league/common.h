/* common.h - shared structs, the 3 global lists, MAX limits.  Owner: member 1 */
#ifndef COMMON_H
#define COMMON_H

#include <stdbool.h>

#define MAX_NAME     32
#define MAX_TEAMS    20
#define MAX_SQUAD    25
#define MAX_PLAYERS  (MAX_TEAMS * MAX_SQUAD)   /* 500 */
#define MAX_MATCHES  380
#define MAX_RECORDS  30
#define MAX_T_Number  99                       //Elmeshad
#define DATE_LEN     11                        /* "YYYY-MM-DD" */


typedef enum { GK, DF, MF, FW } Position;

typedef struct {
    int  id;
    char name[MAX_NAME];
    char city[MAX_NAME];
    char stadium[MAX_NAME];
} Team;

typedef struct {
    int      id;
    char     name[MAX_NAME];
    int      number;          /* 1..99 */
    Position position;
    int      teamId;
    int      goals;           /* total */
    int      assists;         /* total */
    int      minutes;         /* total */
} Player;

typedef struct {              /* one player in one match */
    int playerId;
    int goals;
    int assists;
    int minutes;
} PlayerRecord;

typedef struct {
    int          id;
    int          homeTeamId;
    int          awayTeamId;
    int          homeScore;
    int          awayScore;
    char         date[DATE_LEN];
    bool         played;      /* false until the result is saved */
    int          recordCount;
    PlayerRecord playerRecords[MAX_RECORDS];
} Match;

/* the 3 global lists */
typedef struct { Team   items[MAX_TEAMS];   int count; } TeamList;
typedef struct { Player items[MAX_PLAYERS]; int count; } PlayerList;
typedef struct { Match  items[MAX_MATCHES]; int count; } MatchList;

extern TeamList   teams;
extern PlayerList players;
extern MatchList  matches;

/* which list to look at; id = last id + 1, or 1 if the list is empty */
typedef enum { L_TEAMS, L_PLAYERS, L_MATCHES } ListKind;
int generateId(ListKind list);


#endif

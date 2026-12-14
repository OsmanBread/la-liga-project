/* matches.c - matches and results.  Owner: member 5 */
#include <stdio.h>
#include <string.h>

#include "matches.h"
#include "../3-teams/teams.h"




void getMatchs(const char* names[])
{
    static char text[MAX_MATCHES][2 * MAX_NAME + DATE_LEN + 10];

    for (int i = 0; i < matches.count; i++) {
        Team* home = getTeamById(matches.items[i].homeTeamId);
        Team* away = getTeamById(matches.items[i].awayTeamId);

        snprintf(text[i], sizeof text[i], "%s vs %s  (%s)",
            home != NULL ? home->name : "?",
            away != NULL ? away->name : "?",
            matches.items[i].date);

        names[i] = text[i];
    }
}


/* ---------- addMatch: NULL if a team is missing, equal, or the list is full ---------- */
Match *addMatch(int homeTeamId, int awayTeamId, const char *date)
{
    Match *match;

    if (homeTeamId == awayTeamId) {
        return NULL;
    }
    if (getTeamById(homeTeamId) == NULL || getTeamById(awayTeamId) == NULL) {
        return NULL;
    }
    if (matches.count >= MAX_MATCHES) {
        return NULL;
    }

    match = &matches.items[matches.count];
    match->id         = generateId(L_MATCHES);
    match->homeTeamId = homeTeamId;
    match->awayTeamId = awayTeamId;
    match->homeScore  = 0;
    match->awayScore  = 0;
    snprintf(match->date, DATE_LEN, "%s", date != NULL ? date : "");
    match->played      = false;
    match->recordCount = 0;
    matches.count++;
    return match;
}

/* ---------- setMatchResult: saves the score and marks the match played ---------- */
bool setMatchResult(int matchId, int homeScore, int awayScore)
{
    Match *match = getMatchById(matchId);

    if (match == NULL) {
        return false;
    }
    if (homeScore < 0 || awayScore < 0) {
        return false;
    }
    if (match->played == true)
    {
        return false;
    }

    match->homeScore = homeScore;
    match->awayScore = awayScore;
    match->played    = true;
    return true;
}

/* ---------- getMatchResult: NULL if the match is not found or not played ---------- */
const char *getMatchResult(int matchId)
{
    Match *match = getMatchById(matchId);

    if (match == NULL || !match->played) {
        return NULL;
    }
    if (match->homeScore > match->awayScore) {
        return RESULT_HOME;
    }
    if (match->homeScore < match->awayScore) {
        return RESULT_AWAY;
    }
    return RESULT_DRAW;
}

/* ---------- getMatchById: NULL if not found ---------- */
Match *getMatchById(int matchId)
{
    int i;

    for (i = 0; i < matches.count; i++) {
        if (matches.items[i].id == matchId) {
            return &matches.items[i];
        }
    }
    return NULL;
}

/* ---------- getAllMatches: a copy of the matches list ---------- */
MatchList getAllMatches(void)
{
    return matches;
}

/* ---------- printMatches ---------- */
void printMatches(void)
{
    int i;

    if (matches.count == 0) {
        printf("No matches yet.\n");
        return;
    }
    printf("%-4s %-10s %-34s %-8s %s\n",
           "ID", "Date", "Match", "Score", "Result");
    for (i = 0; i < matches.count; i++) {
        Match *match = &matches.items[i];
        Team *home = getTeamById(match->homeTeamId);
        Team *away = getTeamById(match->awayTeamId);
        char line[MAX_NAME * 2 + 4];

        snprintf(line, sizeof line, "%s vs %s",
                 home != NULL ? home->name : "?",
                 away != NULL ? away->name : "?");
        if (match->played) {
            printf("%-4d %-10s %-34s %d-%-6d %s\n", match->id, match->date,
                   line, match->homeScore, match->awayScore,
                   getMatchResult(match->id));
        } else {
            printf("%-4d %-10s %-34s %-8s %s\n", match->id, match->date,
                   line, "-", "not played");
        }
    }
}

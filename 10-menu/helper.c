#include "helper.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
  
/* ---------- generateId: last id + 1, or 1 if the list is empty ---------- */
int generateId(ListKind list)
{
    switch (list) {
    case L_TEAMS:
        return teams.count == 0 ? 1 : teams.items[teams.count - 1].id + 1;
    case L_PLAYERS:
        return players.count == 0 ? 1 : players.items[players.count - 1].id + 1;
    case L_MATCHES:
        return matches.count == 0 ? 1 : matches.items[matches.count - 1].id + 1;
    }
    return 1;
}


/* ---------- small input helpers (fgets based, no scanf) ---------- */
bool readInt(const char *prompt, int *out)
{
    char line[64];

    printf("%s", prompt);

    if (fgets(line, sizeof line, stdin) == NULL)
        return false;

    // Check whether the entire line was read
    if (strchr(line, '\n') == NULL) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;

        return false;
    }

    char *end;
    errno = 0;
    long value = strtol(line, &end, 10);

    // Skip trailing whitespace
    while (isspace((unsigned char)*end))
        end++;

    if (end == line || *end != '\0' ||
        errno == ERANGE || value < INT_MIN || value > INT_MAX)
        return false;

    *out = (int)value;
    return true;
}

bool readText(const char *prompt, char *out, size_t size)
{
    if (out == NULL || size == 0)
        return false;

    printf("%s", prompt);

    if (fgets(out, size, stdin) == NULL) {
        out[0] = '\0';
        return false;
    }

    char *newline = strchr(out, '\n');

    if (newline != NULL) {
        *newline = '\0';
    }
    else {
        int ch = getchar();

        if (ch != '\n' && ch != EOF) {
            while (ch != '\n' && ch != EOF)
                ch = getchar();

            out[0] = '\0';
            return false;
        }
    }

    // Remove leading whitespace
    char *start = out;
    while (isspace((unsigned char)*start))
        start++;

    // Remove trailing whitespace
    char *end = start + strlen(start);
    while (end > start && isspace((unsigned char)end[-1]))
        end--;

    *end = '\0';

    // Reject empty or whitespace-only input
    if (*start == '\0') {
        out[0] = '\0';
        return false;
    }

    // Move trimmed text to the beginning of the buffer
    memmove(out, start, (size_t)(end - start) + 1);

    return true;
}


bool isValidNumber(int value, int min, int max){
    return (value >= min) && (value <= max);
}


#ifndef HELPER_H
#define HELPER_H

#include "../1-common-league/common.h"

bool readInt(const char *prompt, int *out);
bool readText(const char *prompt, char *out, size_t size);

bool isValidNumber(int value, int min, int max);
int generateId(ListKind list);


#endif
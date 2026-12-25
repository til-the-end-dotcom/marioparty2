#ifndef _GCC_STRING_H
#define _GCC_STRING_H

#include "ultra64.h"
#include "common_structs.h"

unsigned int strlen(const char *);

int strcmp(const char *, const char *);
char *strcpy(char *, const char *);
char *strchr(const char *, int);
void *memcpy(void *, const void *, unsigned int);

#endif

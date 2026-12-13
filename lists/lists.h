#ifndef LISTS_H
#define LISTS_H

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "../strings/cdstring.h"

typedef struct {
    size_t length;
    size_t size;
    size_t cap;
    String** data;
} StringList;

StringList CreateStringList();

void AddString(StringList *list, String* string);

void AddStringCopy(StringList *list, String* string);

StringList SplitString(String string, char splitChar);

void FreeStringList(StringList* stringList);

#endif // LISTS_H
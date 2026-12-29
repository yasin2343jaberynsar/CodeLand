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

StringList CreateStringList(); // creates a list

void AddString(StringList *list, String* string); // adds a string to the list (by address)

void AddStringCopy(StringList *list, String* string); // adds a string to the list (copys first)

void AddCString(StringList *list, char* string); // adds a char* to a list

StringList SplitString(String string, char splitChar); // splits a string into a list

void FreeStringList(StringList* stringList); // frees the list

void InsertString(StringList* list, String* string, size_t index); // inserts a string to the list

void DeleteString(StringList* list, size_t index); // delete a string from the list

#endif // LISTS_H
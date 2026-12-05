#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

size_t CharacterArrayLength(char* string); // calculates the length of a char*

typedef struct {
    size_t length;
    int lines; // for calculating line numbers faster
    char* content;
} String; // main String system

String CreateString(char* string); // creates a string

void FreeString(String *str); // frees the created string

int CheckString(String str); // checks string. returns 0 if the string's content is NULL or 1 if not

int PopLastLetter(String* str); // Pops last letter of a string
#ifndef CDSTRING_H
#define CDSTRING_H

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <math.h>

size_t CharacterArrayLength(char* string); // calculates the length of a char*

typedef struct {
    size_t length;
    int lines; // for calculating line numbers faster
    size_t cap;
    char* content;
} String; // main String system

String CreateString(char* string); // creates a string

void FreeString(String *str); // frees the created string

int CheckString(String str); // checks string. returns 0 if the string's content is NULL or 1 if not

int PopLastLetter(String* str); // Pops last letter of a string

int AppendToString(String* str, String* str2); // adds 2 strings

int AppendCharToString(String* str, char character); // adds a character to a string

char GetLetterIn(String* str, unsigned long long index); // finds the letter in an index of a string

int ClearString(String* str); // Clears the string

#endif // CDSTRING_H
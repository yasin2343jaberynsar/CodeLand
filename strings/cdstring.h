#ifndef CDSTRING_H
#define CDSTRING_H

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <math.h>

size_t CharacterArrayLength(char* string); // calculates the length of a char*


typedef struct {
    size_t length;
    size_t lines; // for calculating line numbers faster
    size_t cap;
    char* content;
} String; // main String system

String CreateString(char* string); // creates a string

void FreeString(String *str); // frees the created string

int CheckString(String str); // checks string. returns 0 if the string's content is NULL or 1 if not

int PopLastLetter(String* str); // Pops last letter of a string

int AppendToString(String* str, String* str2); // adds 2 strings

int AppendCharToString(String* str, char character); // adds a character to a string

int AppendCharArrayToString(String* str, char* characterArray); // adds a character array to a string

char GetLetterIn(String* str, size_t index); // finds the letter in an index of a string

int InsertCharacter(String* str, size_t index, char character); // Inserts a character at an index

int DeleteCharacter(String* str, size_t index); // removes a character in the string

int ClearString(String* str); // Clears the string

int StringsEqual(String str1, String str2); // checks if 2 strings are equal

int StringAndCStrEqual(String str1, char *str2); // checks if a string and a char* are equal (may be slow for large checks)

String IntToString(int value); // converts and Integer to a String

#endif // CDSTRING_H
#ifndef FILES_H
#define FILES_H

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "../strings/cdstring.h"
#include "../lists/lists.h"

typedef struct
{
    String content;
    String path;
    FILE* file;
} File;

File ReadFile(char* FilePath); // reads a file

StringList ListFiles(char* path); // lists the files in a directory

int IsDirectory(char* path); // checks if the given path is a directory or not

int CheckFile(File file); // checks file safety use

void FreeFile(File* file); // frees and destroys a file

#endif // FILES_H
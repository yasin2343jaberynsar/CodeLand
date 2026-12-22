#ifndef FILES_H
#define FILES_H

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <dirent.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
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

int Exists(char* path); // checks if a file exists

int CheckFile(File file); // checks file safety use

void FreeFile(File* file); // frees and destroys a file

int CreateDirectory(char* path); // creates a directory

#endif // FILES_H
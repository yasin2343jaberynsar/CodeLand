#ifndef FILES_H
#define FILES_H

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include "../strings/cdstring.h"

typedef struct
{
    String content;
    String path;
    FILE* file;
} File;

File ReadFile(char* FilePath);

int CheckFile(File file);

void FreeFile(File* file);

#endif // FILES_H
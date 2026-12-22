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
    FILE *file;
} File;

File ReadFile(char* FilePath){
    String path = CreateString(FilePath);
    if (!CheckString(path)){
        printf("\033[31mCould not allocate memory\033[0m\n");
        exit(EXIT_FAILURE);
    }

    FILE* file = fopen(path.content, "r");
    if (!file){
        FreeString(&path);
        printf("\033[31mCould not load file\033[0m\n");
        return (File){(String){0, 0, 0, NULL}, (String){0, 0, 0, NULL}, NULL};
    }

    String content = CreateString("");

    char buffer[10240];

    size_t BytesRead = 0;
    while ((BytesRead = fread(buffer, 1, sizeof(buffer) - 1, file)) > 0){
        buffer[BytesRead] = '\0';

        String Temp = CreateString(buffer);
        if (!CheckString(Temp)){
            printf("\033[31mCould not allocate memory\033[0m\n");
            exit(EXIT_FAILURE);
        }

        AppendToString(&content, &Temp);
        if (!CheckString(content)){
            printf("\033[31mCould not allocate memory\033[0m\n");
            exit(EXIT_FAILURE);
        }

        FreeString(&Temp);
    }

    File FileReturn = {0};
    FileReturn.content = content;
    FileReturn.path = path;
    FileReturn.file = file;

    return FileReturn;
}

StringList ListFiles(char* path){
    StringList lst = CreateStringList();

    struct dirent *de;

    DIR *dr = opendir(path);
    if (!dr){
        printf("Could not open path '%s'\n", path);
        return lst; // empty list
    }

    while ((de = readdir(dr)) != NULL) {
        if (!strcmp(".", de->d_name) || !strcmp("..", de->d_name)){
            continue;
        }
        AddCString(&lst, de->d_name);
    }

    return lst;
}

int IsDirectory(char* path){
    struct stat FilePath;

    if (stat(path, &FilePath) != 0){
        return 0;
    }

    return S_ISDIR(FilePath.st_mode);
}

int Exists(char* path){
    return (access(path, F_OK) == 0) ? (1) : (0);
}

int CheckFile(File file){
    if (!CheckString(file.content)){
        return 0;
    }
    if (!CheckString(file.path)){
        return 0;
    }
    if (file.file == NULL){
        return 0;
    }

    return 1;
}

void FreeFile(File* file){
    FreeString(&file->path);
    FreeString(&file->content);
    if (file->file != NULL){
        fclose(file->file);
    }
}

int CreateDirectory(char* path){
    return (mkdir(path, 0755) == 0) ? (1) : (0);
}
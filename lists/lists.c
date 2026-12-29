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

StringList CreateStringList(){
    StringList list = {0};

    list.length = 0;
    list.size = 0; // size in bytes. 0 currently
    list.cap = (list.length + 1) * sizeof(String*);
    list.data = malloc(list.cap);

    if (list.data == NULL) {
        printf("\033[31mCould not allocate memory\033[0m\n");
        exit(EXIT_FAILURE);
    }

    return list;
}

void AddString(StringList *list, String* string){
    if (list->cap - ((list->length + 1) * sizeof(String*)) < sizeof(String*)){
        list->cap = ((list->length + 1) + 4) * sizeof(String*);
        String** temp = realloc(list->data, list->cap);
        if (temp == NULL){
            
            printf("\033[31mCould not allocate memory\033[0m\n");
            exit(EXIT_FAILURE);
        }

        list->data = temp;
    }

    list->data[list->length] = string;
    list->length++;
    list->size = list->length * sizeof(String*);
}

void AddStringCopy(StringList *list, String* string){
    if (list->cap - ((list->length + 1) * sizeof(String*)) < sizeof(String*)){
        list->cap = ((list->length + 1) + 4) * sizeof(String*);
        String** temp = realloc(list->data, list->cap);
        if (temp == NULL){
            
            printf("\033[31mCould not allocate memory\033[0m\n");
            exit(EXIT_FAILURE);
        }

        list->data = temp;
    }

    String *str = malloc(sizeof(String));

    *str = CreateString(string->content);
    if (!CheckString(*str)){
        printf("Could not allocate memory\n");
        exit(EXIT_FAILURE);
    }

    list->data[list->length] = str;
    list->length++;
    list->size = list->length * sizeof(String*);
}

void AddCString(StringList *list, char* string){
    if (list->cap - ((list->length + 1) * sizeof(String*)) < sizeof(String*)){
        list->cap = ((list->length + 1) + 4) * sizeof(String*);
        String** temp = realloc(list->data, list->cap);
        if (temp == NULL){
            
            printf("\033[31mCould not allocate memory\033[0m\n");
            exit(EXIT_FAILURE);
        }

        list->data = temp;
    }

    String *str = malloc(sizeof(String));

    *str = CreateString(string);
    if (!CheckString(*str)){
        printf("Could not allocate memory\n");
        exit(EXIT_FAILURE);
    }

    list->data[list->length] = str;
    list->length++;
    list->size = list->length * sizeof(String*);
}

void FreeStringList(StringList* stringList){
    size_t i = 0;
    while (i < stringList->length){
        FreeString(stringList->data[i]);
        i++;
    }

    free(stringList->data);

    stringList->data = NULL;

    stringList->cap = 0;
    stringList->length = 0;
    stringList->size = 0;
}

StringList SplitString(String string, char splitChar){
    StringList list = CreateStringList();

    String temp = CreateString("");
    if (!CheckString(temp)){
        printf("\033[31mCould not allocate memory\033[0m\n");
        exit(EXIT_FAILURE);
    }

    size_t i = 0;
    while (string.content[i] != '\0'){
        if (string.content[i] == splitChar){
            AddStringCopy(&list, &temp);
            ClearString(&temp);
        } else {
            AppendCharToString(&temp, string.content[i]);
        }
        i++;
    }

    AddStringCopy(&list, &temp);


    FreeString(&temp);
    return list;
}

void InsertString(StringList* list, String* string, size_t index){
    if (list->cap - ((list->length + 1) * sizeof(String*)) < sizeof(String*)){
        list->cap = ((list->length + 1) + 4) * sizeof(String*);
        String** temp = realloc(list->data, list->cap);
        if (temp == NULL){
            
            printf("\033[31mCould not allocate memory\033[0m\n");
            exit(EXIT_FAILURE);
        }

        list->data = temp;
    }

    long currentIndex = (long)list->length-1; // start from the letter behind the waiting index
    while ((long)currentIndex >= (long)index){

        list->data[currentIndex + 1] = list->data[currentIndex];
        currentIndex--;
    }
    list->data[index] = string;
    list->length++;
}

void DeleteString(StringList* list, size_t index){
    long currentIndex = index;
    String* deleted = list->data[index];
    while (currentIndex < (long)list->length-1){
        list->data[currentIndex] = list->data[currentIndex+1];
        currentIndex++;
    }
    FreeString(deleted);
    list->length--;
}
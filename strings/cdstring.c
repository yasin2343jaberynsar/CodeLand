#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

size_t CharacterArrayLength(char* string){
    size_t length = 0;
    while (string[length] != '\0'){
        length++;
    }

    return length;
}

typedef struct {
    size_t length;
    int lines; // for calculating line numbers faster
    char* content;
} String;

String CreateString(char* string){
    size_t length = CharacterArrayLength(string);
    String str = {0};

    str.content = (char*)malloc(length + 1);
    if (str.content == NULL){
        printf("Error while allocating memory.");
        return (String){0, 0, NULL};
    }

    str.length = length;
    str.lines = 0;

    size_t i = 0;
    while (string[i] != '\0'){
        str.content[i] = string[i];
        if (str.content[i] == '\n'){
            str.lines++;
        }
        i++;
    }

    str.content[i] = '\0';

    return str;
}

void FreeString(String *str){
    free(str->content);
    str->content = NULL;
    str->length = 0;
    str->lines = 0;
}

int CheckString(String str){
    if (str.content == NULL){
        return 0;
    }

    return 1;
}

int PopLastLetter(String* str){
    if (str->length == 0){
        return 0;
    }

    char* temp = realloc(str->content, str->length);
    if (temp == NULL){
        return 0; // fails
    } else {
        str->length--;
        if (str->content[str->length] == '\n'){
            str->lines--;
        }
        str->content[str->length] = '\0';
        str->content = temp;
    }
    return 1;
}
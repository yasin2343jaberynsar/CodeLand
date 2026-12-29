#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <math.h>

size_t CharacterArrayLength(char* string){
    size_t length = 0;
    while (string[length] != '\0'){
        length++;
    }

    return length;
}

typedef struct {
    size_t length;
    size_t lines; // for calculating line numbers faster
    size_t cap;
    char* content;
} String;

String CreateString(char* string){
    size_t length = CharacterArrayLength(string);
    String str = {0};

    str.length = length;
    str.lines = 0;
    str.cap = length + 64;

    str.content = (char*)malloc(str.cap + 1);
    if (str.content == NULL){
        printf("Error while allocating memory.");
        return (String){0, 0, 0, NULL};
    }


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

int AppendToString(String* str, String* str2) {
    if (str->content == NULL){
        return 0;
    }
    if (str2->content == NULL){
        return 0;
    }
    
    if (str2->length > (str->cap - str->length)){
        str->cap = str->cap + str2->length + 64; // 64 as a pad

        char* temp = realloc(str->content, str->cap + 1);
        if (temp == NULL){
            printf("Could not allocate memory.\n");
            return 0;
        }

        str->content = temp;
    }

    size_t i = 0;
    while (str2->content[i] != '\0'){
        if (str2->content[i] == '\n'){
            str->lines++;
        }
        str->content[str->length] = str2->content[i];
        str->length++;
        i++;
    }

    str->content[str->length] = '\0';
    return 1;
}

int AppendCharToString(String* str, char character) {
    if (str->content == NULL){
        return 0;
    }

    if (character == '\0'){
        return 0;
    }
    
    if (1 > (str->cap - str->length)){
        str->cap = str->cap + 1 + 64; // 64 as a pad

        char* temp = realloc(str->content, str->cap + 1);
        if (temp == NULL){
            printf("Could not allocate memory.\n");
            return 0;
        }

        str->content = temp;
    }

    if (character == '\n'){
        str->lines++;
    }

    str->content[str->length] = character;
    str->length++;
    str->content[str->length] = '\0';

    return 1;
}

void FreeString(String *str){
    free(str->content);
    str->content = NULL;
    str->length = 0;
    str->lines = 0;
    str->cap = 0;
}

int CheckString(String str){
    if (str.content == NULL){
        return 0;
    }

    return 1;
}

int AppendCharArrayToString(String* str, char* characterArray) {

    String temp = CreateString(characterArray);
    if (!CheckString(temp)){
        printf("Could not allocate memory\n");
        return 0;
    }

    if (!AppendToString(str, &temp)){
        printf("Could not append to string");

        FreeString(&temp);
        return 0;
    }

    FreeString(&temp);

    return 1;
}

int PopLastLetter(String* str){
    if (str->length == 0){
        return 0;
    }


    str->length--;
    if (str->content[str->length] == '\n'){
        str->lines--;
    }
    str->content[str->length] = '\0';
    return 1;
}

char GetLetterIn(String* str, size_t index){
    if (index > (str->length - 1)){
        printf("Index out of range.\n");
        return '\0';
    }

    return str->content[index];

}

int InsertCharacter(String* str, size_t index, char character){
    if (index > (str->length)){
        printf("Index out of range.\n");
        return 0;
    }

    if (character == '\0'){
        return 0;
    }
    
    if (1 > (str->cap - str->length)){
        str->cap = str->cap + 1 + 64; // 64 as a pad

        char* temp = realloc(str->content, str->cap + 1);
        if (temp == NULL){
            printf("Could not allocate memory.\n");
            return 0;
        }

        str->content = temp;
    }

    if (character == '\n'){
        str->lines++;
    }


    // move all characters forward
    long currentIndex = (long)str->length;
    while (currentIndex >= (long)index){

        str->content[currentIndex + 1] = str->content[currentIndex];
        currentIndex--;
    }
    str->content[index] = character;
    str->length++;

    return 1;
}

int DeleteCharacter(String* str, size_t index){
    if (index >= (str->length)){
        printf("Index out of range.\n");
        return 0;
    }

    if (str->content[index] == '\n'){
        str->lines--;
    }

    // move all characters forward
    long currentIndex = (long)str->length;
    char prevChar = str->content[currentIndex];
    char temp = str->content[currentIndex];
    while (currentIndex > (long)index){
        temp = str->content[currentIndex - 1];
        str->content[currentIndex - 1] = prevChar;
        prevChar = temp;
        currentIndex--;
    }
    str->length--;

    return 1;
}

int StringsEqual(String str1, String str2){
    if (str1.lines != str2.lines || str1.length != str2.length) {
        return 0;
    }

    size_t i = 0;
    while (str2.content[i] != '\0'){
        if (str1.content[i] != str2.content[i]){
            return 0;
        }
        i++;
    }

    return 1;
}

int StringAndCStrEqual(String str1, char *str2){
    String string2 = CreateString(str2);
    if (!CheckString(string2)){
        printf("Could not allocate memory\n");
        exit(EXIT_FAILURE);
    }
    int are_equal = StringsEqual(str1, string2);
    FreeString(&string2);
    return are_equal;
}

int ClearString(String* str){
    str->length = 0;
    str->lines = 0;
    str->content[0] = '\0';

    return 1;
}

String IntToString(int value){
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "%d", value);
    return CreateString(buffer);
}
#include <string.h>
#include "lists/lists.h"
#include "strings/cdstring.h"

#define COLOR_DEFAULT       "#D4D4D4"
#define COLOR_KEYWORD       "#C586C0"
#define COLOR_TYPE          "#4EC9B0"
#define COLOR_PREPROCESSOR  "#DCDCAA"
#define COLOR_STRING        "#CE9178"
#define COLOR_NUMBER        "#B5CEA8"
#define COLOR_COMMENT       "#6A9955"
#define COLOR_LINE_NUMBER   "#6A737D"
#define COLOR_CURSOR        "#00A8E8"

static const char* TYPES[] = {
    "int", "char", "float", "double", "long",
    "signed", "unsigned", "size_t", "short",
    "complex", "imaginary", NULL
};

static const char* KEYWORDS[] = {
    "if", "else", "for", "while", "void", "struct",
    "typedef", "union", "enum", "const", "return",
    "break", "continue", "switch", "case", "default",
    "do", "goto", "volatile", "static", "extern",
    "register", "restrict", "inline", "sizeof", "NULL", NULL
};

static const char* PREPROCESSORS[] = {
    "#include", "#define", NULL
};

typedef struct {
    size_t start_index;
    size_t end_index;
    char* color;
} Token;

typedef struct {
    size_t length;
    Token* tokens;
} Tokens;

Tokens TokenizeLine(String line){
    size_t cap = sizeof(Token) * 3;
    Tokens tokens = { 0, malloc(cap) };
    if (tokens.tokens == NULL){
        printf("Could not allocate memory for syntax highlighting, try launching the editor with -nsh to turn off syntax highlighing next time\n");
        free(tokens.tokens);
        exit(EXIT_FAILURE);
    }

    int quoteOpened = 0;
    int quoteChar = '\0';
    int quoteStartIndex = -1;
    char word[line.length];
    int wordCounter = 0;
    int isNum = 0;

    size_t stIndex = 0;
    while (line.content[stIndex] == ' '){
        stIndex++;
    }

    size_t i = stIndex;
    while (line.content[i] != '\0'){
        if (line.content[0] == '/' && line.content[1] == '/'){
            if (cap <= (tokens.length + 1) * sizeof(Token)){
                cap = cap + (2 * sizeof(Token));
                Tokens temp = { tokens.length+1, realloc(tokens.tokens, cap) };

                if (temp.tokens == NULL){
                    printf("Could not allocate memory for syntax highlighting, try launching the editor with -nsh to turn off syntax highlighing next time\n");
                    free(tokens.tokens);
                    exit(EXIT_FAILURE);
                }

                tokens.tokens = temp.tokens;
            }

            tokens.tokens[tokens.length] = (Token){ 0, line.length-1, COLOR_COMMENT };
            tokens.length++;
            quoteOpened = 0;
            quoteChar = '\0';
            quoteStartIndex = -1;
            break;
        } else {
            if ((line.content[i] == '"' || line.content[i] == '\'') && quoteOpened == 0){
                quoteOpened = 1;
                quoteChar = line.content[i];
                quoteStartIndex = i;
            } else if (line.content[i] == quoteChar && quoteOpened == 1){
                if (cap <= (tokens.length + 1) * sizeof(Token)){
                    cap = cap + (2 * sizeof(Token));
                    Tokens temp = { tokens.length+1, realloc(tokens.tokens, cap) };

                    if (temp.tokens == NULL){
                        printf("Could not allocate memory for syntax highlighting, try launching the editor with -nsh to turn off syntax highlighing next time\n");
                        free(tokens.tokens);
                        exit(EXIT_FAILURE);
                    }

                    tokens.tokens = temp.tokens;
                }

                tokens.tokens[tokens.length] = (Token){ quoteStartIndex, i, COLOR_STRING };
                tokens.length++;
                quoteOpened = 0;
                quoteChar = '\0';
                quoteStartIndex = -1;
            } else if (quoteOpened == 0){
                if (line.content[i] == ' ' || line.content[i] == '(' || line.content[i] == ')'){
                    word[0] = '\0';
                    wordCounter = 0;
                } else {
                    word[wordCounter] = line.content[i];
                    word[wordCounter+1] = '\0';
                    wordCounter++;
                }
            }

            int digitIndex = 0;
            int start = -1;
            while (word[digitIndex] != '\0'){
                if ((word[digitIndex] >= '0' && word[digitIndex] <= '9') || (word[digitIndex] == '.' || word[digitIndex] == '-')){
                    if (start == -1){
                        start = digitIndex;
                    }
                } else {
                    break;
                }

                digitIndex++;
            }
            digitIndex--;
            if (start != -1){
                printf("sh\n");
                if (cap <= (tokens.length + 1) * sizeof(Token)){
                    cap = cap + (2 * sizeof(Token));
                    Tokens temp = { tokens.length+1, realloc(tokens.tokens, cap) };

                    if (temp.tokens == NULL){
                        printf("Could not allocate memory for syntax highlighting, try launching the editor with -nsh to turn off syntax highlighing next time\n");
                        free(tokens.tokens);
                        exit(EXIT_FAILURE);
                    }

                    tokens.tokens = temp.tokens;
                }

                tokens.tokens[tokens.length] = (Token){ start+i, digitIndex+i, COLOR_NUMBER };
                tokens.length++;
                quoteOpened = 0;
                quoteChar = '\0';
                quoteStartIndex = -1;
                wordCounter = 0;
                word[0] = '\0';
            }
    
            int typeIndex = 0;
            while (TYPES[typeIndex] != NULL){
                if (strcmp(word, TYPES[typeIndex]) == 0) {
                    if (line.content[i + 1] != ' ' && line.content[i + 1] != '(' && line.content[i + 1] != ')') {
                        typeIndex++;
                        continue;
                    }
                    if (cap <= (tokens.length + 1) * sizeof(Token)){
                        cap = cap + (2 * sizeof(Token));
                        Tokens temp = { tokens.length+1, realloc(tokens.tokens, cap) };

                        if (temp.tokens == NULL){
                            printf("Could not allocate memory for syntax highlighting, try launching the editor with -nsh to turn off syntax highlighing next time\n");
                            free(tokens.tokens);
                            exit(EXIT_FAILURE);
                        }

                        tokens.tokens = temp.tokens;
                    }

                    tokens.tokens[tokens.length] = (Token){ i-wordCounter + 1, i, COLOR_TYPE };
                    tokens.length++;
                    quoteOpened = 0;
                    quoteChar = '\0';
                    quoteStartIndex = -1;
                    wordCounter = 0;
                    word[0] = '\0';
                
                }
                typeIndex++;
            }

            int preIndex = 0;
            while (PREPROCESSORS[preIndex] != NULL){
                if (strcmp(word, PREPROCESSORS[preIndex]) == 0) {
                    if (line.content[i + 1] != ' ' && line.content[i + 1] != '(' && line.content[i + 1] != ')') {
                        preIndex++;
                        continue;
                    }
                    if (cap <= (tokens.length + 1) * sizeof(Token)){
                        cap = cap + (2 * sizeof(Token));
                        Tokens temp = { tokens.length+1, realloc(tokens.tokens, cap) };

                        if (temp.tokens == NULL){
                            printf("Could not allocate memory for syntax highlighting, try launching the editor with -nsh to turn off syntax highlighing next time\n");
                            free(tokens.tokens);
                            exit(EXIT_FAILURE);
                        }

                        tokens.tokens = temp.tokens;
                    }

                    tokens.tokens[tokens.length] = (Token){ i-wordCounter + 1, i, COLOR_PREPROCESSOR };
                    tokens.length++;
                    quoteOpened = 0;
                    quoteChar = '\0';
                    quoteStartIndex = -1;
                    wordCounter = 0;
                    word[0] = '\0';
                
                }
                preIndex++;
            }

            int keyIndex = 0;
            while (KEYWORDS[keyIndex] != NULL){
                if (strcmp(word, KEYWORDS[keyIndex]) == 0) {
                    if (line.content[i + 1] != ' ' && line.content[i + 1] != '(' && line.content[i + 1] != ')') {
                        keyIndex++;
                        continue;
                    }
                    if (cap <= (tokens.length + 1) * sizeof(Token)){
                        cap = cap + (2 * sizeof(Token));
                        Tokens temp = { tokens.length+1, realloc(tokens.tokens, cap) };

                        if (temp.tokens == NULL){
                            printf("Could not allocate memory for syntax highlighting, try launching the editor with -nsh to turn off syntax highlighing next time\n");
                            free(tokens.tokens);
                            exit(EXIT_FAILURE);
                        }

                        tokens.tokens = temp.tokens;
                    }

                    tokens.tokens[tokens.length] = (Token){ i-wordCounter + 1, i, COLOR_KEYWORD };
                    tokens.length++;
                    quoteOpened = 0;
                    quoteChar = '\0';
                    quoteStartIndex = -1;
                    wordCounter = 0;
                    word[0] = '\0';
                
                }
                keyIndex++;
            }

            i++;
        }
    }
    return tokens;
}

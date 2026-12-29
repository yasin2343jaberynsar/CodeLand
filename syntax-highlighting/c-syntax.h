#include <string.h>
#include "lists/lists.h"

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

Tokens TokenizeLine(String line);

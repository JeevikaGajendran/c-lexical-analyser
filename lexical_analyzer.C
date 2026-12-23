#include <ctype.h>
#include <stdio.h>
#include <string.h>

#define MAX_TOKEN 256
#define MAX_SYMBOLS 100

struct Symbol {
    char name[MAX_TOKEN];
    char type[16];
};

static struct Symbol table[MAX_SYMBOLS];
static int symbolCount = 0;

static int inList(const char *s, const char *list[], int n) {
    for (int i = 0; i < n; i++)
        if (strcmp(s, list[i]) == 0)
            return 1;
    return 0;
}

int isKeyword(const char *s) {
    static const char *kw[] = {
        "auto", "break", "case", "char", "const", "continue", "default", "do",
        "double", "else", "enum", "extern", "float", "for", "goto", "if",
        "int", "long", "register", "return", "short", "signed", "sizeof", "static",
        "struct", "switch", "typedef", "union", "unsigned", "void", "volatile", "while"
    };
    return inList(s, kw, 32);
}

int isDatatype(const char *s) {
    static const char *types[] = {
        "int", "float", "char", "double", "void", "short", "long", "signed", "unsigned"
    };
    return inList(s, types, 9);
}

int isOperator(const char *s) {
    static const char *ops[] = {
        "+", "-", "*", "/", "%", "=", "<", ">", "!", "&", "|", "^", "~", "?", ":", ".",
        "++", "--", "==", "!=", "<=", ">=", "&&", "||", "<<", ">>", "->",
        "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>="
    };
    return inList(s, ops, (int)(sizeof(ops) / sizeof(ops[0])));
}

int isDelimiter(const char *s) {
    return strlen(s) == 1 && strchr(";,(){}[]", s[0]) != NULL;
}

int isIdentifier(const char *s) {
    if (!(isalpha((unsigned char)s[0]) || s[0] == '_'))
        return 0;
    for (int i = 1; s[i]; i++)
        if (!(isalnum((unsigned char)s[i]) || s[i] == '_'))
            return 0;
    return !isKeyword(s);
}

int isLiteral(const char *s) {
    size_t n = strlen(s);
    if (s[0] == '"' || s[0] == '\'')
        return n >= 2 && s[n - 1] == s[0];

    int i = 0, dots = 0, digits = 0;
    for (; isdigit((unsigned char)s[i]) || s[i] == '.'; i++) {
        if (s[i] == '.')
            dots++;
        else
            digits++;
    }
    while (s[i] && strchr("fFlLuU", s[i]))
        i++;
    return digits > 0 && dots <= 1 && s[i] == '\0';
}

static void append(char *token, int *len, int c) {
    if (*len < MAX_TOKEN - 1) {
        token[(*len)++] = (char)c;
        token[*len] = '\0';
    }
}

/* Reads the next token. Returns 0 at end of file. */
int getToken(FILE *fp, char *token) {
    int c, next, len = 0;
    token[0] = '\0';

    /* Skip whitespace, comments and preprocessor lines */
    while ((c = fgetc(fp)) != EOF) {
        if (isspace(c))
            continue;
        if (c == '#') {
            int prev = 0;
            while ((c = fgetc(fp)) != EOF && !(c == '\n' && prev != '\\'))
                if (c != '\r')
                    prev = c;
            continue;
        }
        if (c == '/') {
            next = fgetc(fp);
            if (next == '/') {
                while ((c = fgetc(fp)) != EOF && c != '\n')
                    ;
                continue;
            }
            if (next == '*') {
                int prev = 0;
                while ((c = fgetc(fp)) != EOF && !(prev == '*' && c == '/'))
                    prev = c;
                continue;
            }
            if (next != EOF)
                ungetc(next, fp);
        }
        break;
    }
    if (c == EOF)
        return 0;

    append(token, &len, c);

    if (isalpha(c) || c == '_') {                      /* word */
        while ((c = fgetc(fp)) != EOF && (isalnum(c) || c == '_'))
            append(token, &len, c);
        if (c != EOF)
            ungetc(c, fp);
    } else if (isdigit(c)) {                           /* number */
        while ((c = fgetc(fp)) != EOF && (isalnum(c) || c == '.'))
            append(token, &len, c);
        if (c != EOF)
            ungetc(c, fp);
    } else if (c == '"' || c == '\'') {                /* string or character */
        int quote = c;
        while ((c = fgetc(fp)) != EOF && c != '\n') {
            append(token, &len, c);
            if (c == '\\') {
                if ((c = fgetc(fp)) != EOF)
                    append(token, &len, c);
            } else if (c == quote) {
                break;
            }
        }
    } else if (isOperator(token)) {                    /* longest operator */
        while ((c = fgetc(fp)) != EOF) {
            char longer[MAX_TOKEN];
            snprintf(longer, sizeof(longer), "%.3s%c", token, c);
            if (!isOperator(longer)) {
                ungetc(c, fp);
                break;
            }
            append(token, &len, c);
        }
    }
    return 1;
}

void addSymbol(const char *name, const char *type) {
    for (int i = 0; i < symbolCount; i++)
        if (strcmp(table[i].name, name) == 0)
            return;
    if (symbolCount < MAX_SYMBOLS) {
        snprintf(table[symbolCount].name, MAX_TOKEN, "%s", name);
        snprintf(table[symbolCount].type, sizeof(table[0].type), "%.15s", type);
        symbolCount++;
    }
}

static const char *classify(const char *s) {
    if (isKeyword(s))    return "Keyword";
    if (isIdentifier(s)) return "Identifier";
    if (isLiteral(s))    return "Literal";
    if (isOperator(s))   return "Operator";
    if (isDelimiter(s))  return "Delimiter";
    return "Unknown";
}

int main(void) {
    FILE *fp = fopen("input.c", "r");
    if (fp == NULL) {
        printf("Error: could not open input.c\n");
        return 1;
    }

    char token[MAX_TOKEN];
    char type[16] = "";
    char pending[MAX_TOKEN] = "";   /* name waiting to be checked */
    int expectName = 0, depth = 0;

    printf("%-20s %s\n", "TOKEN", "TYPE");
    printf("-----------------------------------\n");

    while (getToken(fp, token)) {
        printf("%-20s %s\n", token, classify(token));

        /* A name followed by '(' is a function, not a variable */
        if (pending[0]) {
            if (strcmp(token, "(") != 0)
                addSymbol(pending, type);
            pending[0] = '\0';
        }

        if (isDatatype(token)) {
            snprintf(type, sizeof(type), "%.15s", token);
            expectName = 1;
        } else if (expectName && isIdentifier(token)) {
            strcpy(pending, token);
            expectName = 0;
        } else if (strcmp(token, "(") == 0) {
            depth++;
            expectName = 0;
        } else if (strcmp(token, ")") == 0) {
            if (depth > 0)
                depth--;
            expectName = 0;
        } else if (strcmp(token, ",") == 0) {
            expectName = (depth == 0 && type[0] != '\0');
        } else if (strcmp(token, ";") == 0 || strcmp(token, "{") == 0) {
            type[0] = '\0';
            expectName = 0;
            depth = 0;
        }
    }
    if (pending[0])
        addSymbol(pending, type);

    printf("\nSYMBOL TABLE\n");
    printf("-----------------------------------\n");
    printf("%-20s %s\n", "VARIABLE", "DATA TYPE");
    for (int i = 0; i < symbolCount; i++)
        printf("%-20s %s\n", table[i].name, table[i].type);

    fclose(fp);
    return 0;
}

/*
 * Practical 01: Lexical Analyzer
 * Simple C program to tokenize source code and print tokens and symbol table
 */

#include <stdio.h>
#include <ctype.h>
#include <string.h>

char keywords[10][10] = {
    "int", "float", "char", "if", "else", "while", "for", "return", "void"
};

char symbolTable[50][20];
int symbolCount = 0;

int isKeyword(char *word) {
    for (int i = 0; i < 9; i++) {
        if (strcmp(keywords[i], word) == 0) {
            return 1;
        }
    }
    return 0;
}

int isOperator(char ch) {
    char ops[] = "+-*/%=<>";
    for (int i = 0; ops[i] != '\0'; i++) {
        if (ch == ops[i]) return 1;
    }
    return 0;
}

int isDelimiter(char ch) {
    char delims[] = ";,(){}[]";
    for (int i = 0; delims[i] != '\0'; i++) {
        if (ch == delims[i]) return 1;
    }
    return 0;
}

void addToSymbolTable(char *word) {
    for (int i = 0; i < symbolCount; i++) {
        if (strcmp(symbolTable[i], word) == 0) {
            return; // already exists
        }
    }
    strcpy(symbolTable[symbolCount++], word);
}

int main() {
    FILE *fp;
    char ch;
    char buffer[50];
    int idx = 0;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: Cannot open input.txt\n");
        return 1;
    }

    printf("----------------------------------------\n");
    printf("        LEXICAL ANALYSIS TOKENS\n");
    printf("----------------------------------------\n");
    printf("%-18s %s\n", "Token Type", "Lexeme");
    printf("----------------------------------------\n");

    while ((ch = fgetc(fp)) != EOF) {
        // Skip comments //
        if (ch == '/') {
            char next = fgetc(fp);
            if (next == '/') {
                while ((ch = fgetc(fp)) != '\n' && ch != EOF);
                continue;
            } else {
                ungetc(next, fp);
            }
        }

        // Operators
        if (isOperator(ch)) {
            printf("%-18s %c\n", "OPERATOR", ch);
            continue;
        }

        // Delimiters
        if (isDelimiter(ch)) {
            printf("%-18s %c\n", "DELIMITER", ch);
            continue;
        }

        // Numbers
        if (isdigit(ch)) {
            idx = 0;
            buffer[idx++] = ch;
            while (isdigit(ch = fgetc(fp))) {
                buffer[idx++] = ch;
            }
            buffer[idx] = '\0';
            ungetc(ch, fp);
            printf("%-18s %s\n", "CONSTANT", buffer);
            continue;
        }

        // Identifiers or Keywords
        if (isalpha(ch) || ch == '_') {
            idx = 0;
            buffer[idx++] = ch;
            while (isalnum(ch = fgetc(fp)) || ch == '_') {
                buffer[idx++] = ch;
            }
            buffer[idx] = '\0';
            ungetc(ch, fp);

            if (isKeyword(buffer)) {
                printf("%-18s %s\n", "KEYWORD", buffer);
            } else {
                printf("%-18s %s\n", "IDENTIFIER", buffer);
                addToSymbolTable(buffer);
            }
            continue;
        }
    }

    fclose(fp);

    printf("\n----------------------------------------\n");
    printf("              SYMBOL TABLE\n");
    printf("----------------------------------------\n");
    printf("%-8s %s\n", "S.No", "Identifier");
    printf("----------------------------------------\n");
    for (int i = 0; i < symbolCount; i++) {
        printf("%-8d %s\n", i + 1, symbolTable[i]);
    }
    printf("----------------------------------------\n");

    return 0;
}

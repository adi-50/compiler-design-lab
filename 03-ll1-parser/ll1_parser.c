/*
 * Practical 03: LL(1) Predictive Parser in C
 * Uses parsing table and stack to parse arithmetic expressions
 */

#include <stdio.h>
#include <string.h>

// Stack definition
char stack[100];
int top = -1;

void push(char c) {
    stack[++top] = c;
}

char pop() {
    return stack[top--];
}

void printStack() {
    for (int i = 0; i <= top; i++) {
        printf("%c", stack[i]);
    }
}

// LL(1) table mapping for expression grammar:
// Non-terminals: E (0), R (1, for E'), T (2), Y (3, for T'), F (4)
// Terminals: i (0), + (1), * (2), ( (3), ) (4), $ (5)
char table[5][6][10] = {
    {"TR",  "",    "",    "TR",  "",    ""},   // E
    {"",    "+TR", "",    "",    "#",   "#"},  // R (E')
    {"FY",  "",    "",    "FY",  "",    ""},   // T
    {"",    "#",   "*FY", "",    "#",   "#"},  // Y (T')
    {"i",   "",    "",    "(E)", "",    ""}    // F
};

int getNonTermIndex(char c) {
    switch (c) {
        case 'E': return 0;
        case 'R': return 1;
        case 'T': return 2;
        case 'Y': return 3;
        case 'F': return 4;
        default: return -1;
    }
}

int getTermIndex(char c) {
    switch (c) {
        case 'i': return 0;
        case '+': return 1;
        case '*': return 2;
        case '(': return 3;
        case ')': return 4;
        case '$': return 5;
        default: return -1;
    }
}

int main() {
    char input[50] = "i+i*i$";
    int ip = 0;
    int step = 1;

    // Initialize stack
    push('$');
    push('E');

    printf("====================================================\n");
    printf("           LL(1) PREDICTIVE PARSER IN C\n");
    printf("====================================================\n");
    printf("Input Expression: %s\n\n", input);
    printf("%-6s %-16s %-16s %s\n", "Step", "Stack", "Input", "Action");
    printf("----------------------------------------------------\n");

    while (top >= 0) {
        char x = stack[top];
        char a = input[ip];

        printf("%-6d ", step++);
        // Print stack
        char sCopy[50];
        int sLen = 0;
        for (int i = 0; i <= top; i++) sCopy[sLen++] = stack[i];
        sCopy[sLen] = '\0';
        printf("%-16s %-16s ", sCopy, &input[ip]);

        if (x == '$' && a == '$') {
            printf("ACCEPT (Successfully Parsed)\n");
            break;
        }

        if (x == a) {
            printf("Match '%c'\n", a);
            pop();
            ip++;
        } else if (getNonTermIndex(x) != -1) {
            int row = getNonTermIndex(x);
            int col = getTermIndex(a);

            if (col == -1 || strlen(table[row][col]) == 0) {
                printf("ERROR: No rule for [%c, %c]\n", x, a);
                return 1;
            }

            char *rule = table[row][col];
            printf("Apply %c -> %s\n", x, rule);
            pop();

            // If not epsilon (#), push production in reverse order
            if (strcmp(rule, "#") != 0) {
                int rLen = strlen(rule);
                for (int i = rLen - 1; i >= 0; i--) {
                    push(rule[i]);
                }
            }
        } else {
            printf("ERROR: Unexpected symbol '%c'\n", a);
            return 1;
        }
    }
    printf("====================================================\n");

    return 0;
}

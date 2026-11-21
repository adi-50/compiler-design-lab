/*
 * Practical 04: Operator Precedence Parser in C
 * Simple shift-reduce parsing of expressions using precedence table
 */

#include <stdio.h>
#include <string.h>

char terminals[] = {'+', '*', 'i', '$'};
int numTerms = 4;

// Precedence matrix:
//   '<' : Shift
//   '>' : Reduce
//   '=' : Accept
char table[4][4] = {
    /* + */  {'>', '<', '<', '>'},
    /* * */  {'>', '>', '<', '>'},
    /* i */  {'>', '>', ' ', '>'},
    /* $ */  {'<', '<', '<', '='}
};

int getIndex(char c) {
    for (int i = 0; i < numTerms; i++) {
        if (terminals[i] == c) return i;
    }
    return -1;
}

int main() {
    char input[50] = "i+i*i$";
    char stack[50];
    int top = 0;
    int ip = 0;
    int step = 1;

    stack[top] = '$';

    printf("====================================================\n");
    printf("        OPERATOR PRECEDENCE PARSER IN C\n");
    printf("====================================================\n");
    printf("Terminals: +, *, i (id), $\n\n");
    printf("%-6s %-16s %-10s %-14s %s\n", "Step", "Stack", "Relation", "Input", "Action");
    printf("----------------------------------------------------\n");

    while (1) {
        // Find topmost terminal in stack
        int topTermIdx = top;
        while (topTermIdx >= 0 && stack[topTermIdx] == 'E') {
            topTermIdx--;
        }

        char topTerm = stack[topTermIdx];
        char curr = input[ip];

        int r = getIndex(topTerm);
        int c = getIndex(curr);

        if (r == -1 || c == -1) {
            printf("ERROR: Unknown character\n");
            return 1;
        }

        char rel = table[r][c];

        // Format stack string
        char sBuf[50];
        int sLen = 0;
        for (int i = 0; i <= top; i++) sBuf[sLen++] = stack[i];
        sBuf[sLen] = '\0';

        char relStr[5] = {rel, '\0'};

        if (topTerm == '$' && curr == '$') {
            printf("%-6d %-16s %-10s %-14s ACCEPT\n", step++, sBuf, "=", &input[ip]);
            break;
        }

        if (rel == '<') {
            printf("%-6d %-16s %-10s %-14s Shift '%c'\n", step++, sBuf, relStr, &input[ip], curr);
            stack[++top] = curr;
            ip++;
        } else if (rel == '>') {
            if (stack[top] == 'i') {
                printf("%-6d %-16s %-10s %-14s Reduce 'i' -> E\n", step++, sBuf, relStr, &input[ip]);
                stack[top] = 'E';
            } else if (top >= 2 && stack[top - 2] == 'E' && (stack[top - 1] == '+' || stack[top - 1] == '*') && stack[top] == 'E') {
                char op = stack[top - 1];
                printf("%-6d %-16s %-10s %-14s Reduce 'E %c E' -> E\n", step++, sBuf, relStr, &input[ip], op);
                top -= 2;
                stack[top] = 'E';
            } else {
                printf("ERROR: Cannot reduce handle\n");
                return 1;
            }
        } else {
            printf("ERROR: Invalid syntax\n");
            return 1;
        }
    }
    printf("====================================================\n");

    return 0;
}

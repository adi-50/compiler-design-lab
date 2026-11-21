/*
 * Practical 07: CLR(1) Parser in C
 * Canonical LR(1) parser using lookaheads
 * Grammar:
 *   (1) S -> C C
 *   (2) C -> c C
 *   (3) C -> d
 */

#include <stdio.h>
#include <string.h>

// Action table for 10 CLR(1) states
// Terminals: c (0), d (1), $ (2)
char actionTable[10][3][5] = {
    {"s3", "s4", ""},    // State 0
    {"",   "",   "acc"}, // State 1
    {"s6", "s7", ""},    // State 2
    {"s3", "s4", ""},    // State 3
    {"r3", "r3", ""},    // State 4: C -> d [c, d]
    {"",   "",   "r1"},  // State 5: S -> C C [$]
    {"s6", "s7", ""},    // State 6
    {"",   "",   "r3"},  // State 7: C -> d [$]
    {"r2", "r2", ""},    // State 8: C -> c C [c, d]
    {"",   "",   "r2"}   // State 9: C -> c C [$]
};

// GOTO table: S (0), C (1)
int gotoTable[10][2] = {
    {1, 2},
    {-1, -1},
    {-1, 5},
    {-1, 8},
    {-1, -1},
    {-1, -1},
    {-1, 9},
    {-1, -1},
    {-1, -1},
    {-1, -1}
};

int getTermIdx(char c) {
    switch (c) {
        case 'c': return 0;
        case 'd': return 1;
        case '$': return 2;
        default: return -1;
    }
}

int main() {
    char input[50] = "ccdd$";
    int stateStack[50];
    char symStack[50];
    int top = 0;
    int ip = 0;
    int step = 1;

    stateStack[0] = 0;
    symStack[0] = '$';

    printf("====================================================\n");
    printf("              CLR(1) PARSER IN C\n");
    printf("====================================================\n");
    printf("Grammar:\n");
    printf("  (1) S -> C C\n");
    printf("  (2) C -> c C\n");
    printf("  (3) C -> d\n\n");
    printf("Input: %s\n\n", input);
    printf("%-6s %-16s %-16s %-12s %s\n", "Step", "State Stack", "Symbol Stack", "Input", "Action");
    printf("----------------------------------------------------\n");

    while (1) {
        int s = stateStack[top];
        char a = input[ip];
        int col = getTermIdx(a);

        if (col == -1) {
            printf("ERROR: Unexpected symbol '%c'\n", a);
            return 1;
        }

        char *act = actionTable[s][col];

        char stBuf[50] = "";
        for (int i = 0; i <= top; i++) {
            char tmp[5];
            sprintf(tmp, "%d ", stateStack[i]);
            strcat(stBuf, tmp);
        }

        char syBuf[50] = "";
        for (int i = 0; i <= top; i++) {
            char tmp[5];
            sprintf(tmp, "%c ", symStack[i]);
            strcat(syBuf, tmp);
        }

        if (strcmp(act, "acc") == 0) {
            printf("%-6d %-16s %-16s %-12s ACCEPT\n", step++, stBuf, syBuf, &input[ip]);
            break;
        }

        if (act[0] == 's') {
            int nextS = act[1] - '0';
            printf("%-6d %-16s %-16s %-12s Shift state %d\n", step++, stBuf, syBuf, &input[ip], nextS);
            top++;
            symStack[top] = a;
            stateStack[top] = nextS;
            ip++;
        } else if (act[0] == 'r') {
            int rule = act[1] - '0';
            char lhs;
            int popCount;

            if (rule == 1) { // S -> C C
                lhs = 'S'; popCount = 2;
                printf("%-6d %-16s %-16s %-12s Reduce S -> C C\n", step++, stBuf, syBuf, &input[ip]);
            } else if (rule == 2) { // C -> c C
                lhs = 'C'; popCount = 2;
                printf("%-6d %-16s %-16s %-12s Reduce C -> c C\n", step++, stBuf, syBuf, &input[ip]);
            } else if (rule == 3) { // C -> d
                lhs = 'C'; popCount = 1;
                printf("%-6d %-16s %-16s %-12s Reduce C -> d\n", step++, stBuf, syBuf, &input[ip]);
            }

            top -= popCount;
            int topState = stateStack[top];
            int ntIdx = (lhs == 'S') ? 0 : 1;
            int nextS = gotoTable[topState][ntIdx];

            top++;
            symStack[top] = lhs;
            stateStack[top] = nextS;
        } else {
            printf("%-6d %-16s %-16s %-12s ERROR: Invalid transition\n", step++, stBuf, syBuf, &input[ip]);
            return 1;
        }
    }
    printf("====================================================\n");

    return 0;
}

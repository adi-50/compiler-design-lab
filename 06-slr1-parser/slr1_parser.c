/*
 * Practical 06: SLR(1) Parser in C
 * Uses FOLLOW sets to place reduce actions and parse arithmetic expressions
 * Grammar:
 *   (1) E -> E + T
 *   (2) E -> T
 *   (3) T -> T * F
 *   (4) T -> F
 *   (5) F -> ( E )
 *   (6) F -> id (i)
 */

#include <stdio.h>
#include <string.h>

// Action table for standard 12 SLR(1) states
// Terminals: i (0), + (1), * (2), ( (3), ) (4), $ (5)
char actionTable[12][6][5] = {
    {"s5", "",   "",   "s4", "",   ""},    // State 0
    {"",   "s6", "",   "",   "",   "acc"}, // State 1
    {"",   "r2", "s7", "",   "r2", "r2"},  // State 2
    {"",   "r4", "r4", "",   "r4", "r4"},  // State 3
    {"s5", "",   "",   "s4", "",   ""},    // State 4
    {"",   "r6", "r6", "",   "r6", "r6"},  // State 5
    {"s5", "",   "",   "s4", "",   ""},    // State 6
    {"s5", "",   "",   "s4", "",   ""},    // State 7
    {"",   "s6", "",   "",   "s11",""},    // State 8
    {"",   "r1", "s7", "",   "r1", "r1"},  // State 9
    {"",   "r3", "r3", "",   "r3", "r3"},  // State 10
    {"",   "r5", "r5", "",   "r5", "r5"}   // State 11
};

// GOTO table: E (0), T (1), F (2)
int gotoTable[12][3] = {
    {1,  2,  3},   // State 0
    {-1, -1, -1},  // State 1
    {-1, -1, -1},  // State 2
    {-1, -1, -1},  // State 3
    {8,  2,  3},   // State 4
    {-1, -1, -1},  // State 5
    {-1, 9,  3},   // State 6
    {-1, -1, 10},  // State 7
    {-1, -1, -1},  // State 8
    {-1, -1, -1},  // State 9
    {-1, -1, -1},  // State 10
    {-1, -1, -1}   // State 11
};

int getTermIdx(char c) {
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
    int stateStack[50];
    char symStack[50];
    int top = 0;
    int ip = 0;
    int step = 1;

    stateStack[0] = 0;
    symStack[0] = '$';

    printf("====================================================\n");
    printf("              SLR(1) PARSER IN C\n");
    printf("====================================================\n");
    printf("Input Expression: %s\n\n", input);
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
            int nextS;
            sscanf(&act[1], "%d", &nextS);
            printf("%-6d %-16s %-16s %-12s Shift state %d\n", step++, stBuf, syBuf, &input[ip], nextS);
            top++;
            symStack[top] = a;
            stateStack[top] = nextS;
            ip++;
        } else if (act[0] == 'r') {
            int rule = act[1] - '0';
            char lhs;
            int popCount;

            switch (rule) {
                case 1: lhs = 'E'; popCount = 3; printf("%-6d %-16s %-16s %-12s Reduce E -> E + T\n", step++, stBuf, syBuf, &input[ip]); break;
                case 2: lhs = 'E'; popCount = 1; printf("%-6d %-16s %-16s %-12s Reduce E -> T\n", step++, stBuf, syBuf, &input[ip]); break;
                case 3: lhs = 'T'; popCount = 3; printf("%-6d %-16s %-16s %-12s Reduce T -> T * F\n", step++, stBuf, syBuf, &input[ip]); break;
                case 4: lhs = 'T'; popCount = 1; printf("%-6d %-16s %-16s %-12s Reduce T -> F\n", step++, stBuf, syBuf, &input[ip]); break;
                case 5: lhs = 'F'; popCount = 3; printf("%-6d %-16s %-16s %-12s Reduce F -> ( E )\n", step++, stBuf, syBuf, &input[ip]); break;
                case 6: lhs = 'F'; popCount = 1; printf("%-6d %-16s %-16s %-12s Reduce F -> id\n", step++, stBuf, syBuf, &input[ip]); break;
            }

            top -= popCount;
            int topState = stateStack[top];
            int ntIdx = (lhs == 'E') ? 0 : (lhs == 'T') ? 1 : 2;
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

/*
 * Practical 05: LR(0) Parser in C
 * Simulates LR(0) bottom-up shift-reduce parsing on parenthesis grammar
 * Grammar:
 *   (1) S -> ( S )
 *   (2) S -> a
 */

#include <stdio.h>
#include <string.h>

// Action table:
// States: 0 to 5
// Terminals: ( (0), a (1), ) (2), $ (3)
// Actions:
//   "sX" : shift to state X
//   "rX" : reduce by rule X
//   "acc": accept
char action[6][4][5] = {
    {"s2", "s3", "",   ""},   // State 0
    {"",   "",   "",   "acc"},// State 1
    {"s2", "s3", "",   ""},   // State 2
    {"r2", "r2", "r2", "r2"}, // State 3: S -> a
    {"",   "",   "s5", ""},   // State 4
    {"r1", "r1", "r1", "r1"}  // State 5: S -> ( S )
};

// Goto table for Non-terminal S
int gotoTable[6] = {1, -1, 4, -1, -1, -1};

int getTermIdx(char c) {
    switch (c) {
        case '(': return 0;
        case 'a': return 1;
        case ')': return 2;
        case '$': return 3;
        default: return -1;
    }
}

int main() {
    char input[50] = "((a))$";
    int stateStack[50];
    char symStack[50];
    int top = 0;
    int ip = 0;
    int step = 1;

    stateStack[0] = 0;
    symStack[0] = '$';

    printf("====================================================\n");
    printf("              LR(0) PARSER IN C\n");
    printf("====================================================\n");
    printf("Grammar:\n");
    printf("  (1) S -> ( S )\n");
    printf("  (2) S -> a\n\n");
    printf("Input: %s\n\n", input);
    printf("%-6s %-16s %-16s %-12s %s\n", "Step", "State Stack", "Symbol Stack", "Input", "Action");
    printf("----------------------------------------------------\n");

    while (1) {
        int s = stateStack[top];
        char a = input[ip];
        int col = getTermIdx(a);

        if (col == -1) {
            printf("ERROR: Invalid input symbol '%c'\n", a);
            return 1;
        }

        char *act = action[s][col];

        // Format state stack
        char stBuf[50] = "";
        for (int i = 0; i <= top; i++) {
            char tmp[5];
            sprintf(tmp, "%d ", stateStack[i]);
            strcat(stBuf, tmp);
        }

        // Format sym stack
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
            int nextState = act[1] - '0';
            printf("%-6d %-16s %-16s %-12s Shift state %d\n", step++, stBuf, syBuf, &input[ip], nextState);
            top++;
            symStack[top] = a;
            stateStack[top] = nextState;
            ip++;
        } else if (act[0] == 'r') {
            int rule = act[1] - '0';
            if (rule == 1) { // S -> ( S ) (pop 3)
                printf("%-6d %-16s %-16s %-12s Reduce S -> ( S )\n", step++, stBuf, syBuf, &input[ip]);
                top -= 3;
            } else if (rule == 2) { // S -> a (pop 1)
                printf("%-6d %-16s %-16s %-12s Reduce S -> a\n", step++, stBuf, syBuf, &input[ip]);
                top -= 1;
            }
            int currTopState = stateStack[top];
            int nextState = gotoTable[currTopState];
            top++;
            symStack[top] = 'S';
            stateStack[top] = nextState;
        } else {
            printf("%-6d %-16s %-16s %-12s ERROR\n", step++, stBuf, syBuf, &input[ip]);
            return 1;
        }
    }
    printf("====================================================\n");

    return 0;
}

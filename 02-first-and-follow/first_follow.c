/*
 * Practical 02: FIRST and FOLLOW Set Computation in C
 * Calculates FIRST and FOLLOW for a context-free grammar
 */

#include <stdio.h>
#include <ctype.h>
#include <string.h>

int n = 5; // number of productions
char prod[10][20] = {
    "E=TR",   // E -> T R  (R represents E')
    "R=+TR",  // R -> + T R
    "R=#",    // R -> #    (# represents epsilon)
    "T=FY",   // T -> F Y  (Y represents T')
    "Y=*FY",  // Y -> * F Y
    "Y=#",    // Y -> #
    "F=(E)",  // F -> ( E )
    "F=i"     // F -> id (represented by i)
};

int totalProd = 8;
char firstSet[10][10];
char followSet[10][10];

void addToSet(char *set, char val) {
    for (int i = 0; set[i] != '\0'; i++) {
        if (set[i] == val) return;
    }
    int len = strlen(set);
    set[len] = val;
    set[len + 1] = '\0';
}

void findFirst(char *result, char c) {
    if (!isupper(c)) {
        addToSet(result, c);
        return;
    }

    for (int i = 0; i < totalProd; i++) {
        if (prod[i][0] == c) {
            char rhs = prod[i][2];
            if (!isupper(rhs)) {
                addToSet(result, rhs);
            } else {
                char temp[10] = "";
                findFirst(temp, rhs);
                for (int j = 0; temp[j] != '\0'; j++) {
                    if (temp[j] != '#') {
                        addToSet(result, temp[j]);
                    }
                }
            }
        }
    }
}

void findFollow(char *result, char c) {
    // If start symbol, add $
    if (prod[0][0] == c) {
        addToSet(result, '$');
    }

    for (int i = 0; i < totalProd; i++) {
        for (int j = 2; prod[i][j] != '\0'; j++) {
            if (prod[i][j] == c) {
                char next = prod[i][j + 1];
                if (next != '\0') {
                    char temp[10] = "";
                    findFirst(temp, next);
                    for (int k = 0; temp[k] != '\0'; k++) {
                        if (temp[k] != '#') {
                            addToSet(result, temp[k]);
                        }
                    }
                }
                if (next == '\0' && prod[i][0] != c) {
                    findFollow(result, prod[i][0]);
                }
            }
        }
    }
}

int main() {
    char nonTerms[] = {'E', 'R', 'T', 'Y', 'F'};
    int ntCount = 5;

    printf("----------------------------------------\n");
    printf("         FIRST AND FOLLOW SETS\n");
    printf("----------------------------------------\n");
    printf("Grammar:\n");
    printf("  E -> T E'       (R = E')\n");
    printf("  E'-> + T E' | #\n");
    printf("  T -> F T'       (Y = T')\n");
    printf("  T'-> * F T' | #\n");
    printf("  F -> ( E ) | id (i = id)\n");
    printf("----------------------------------------\n");
    printf("%-14s %-16s %s\n", "Non-Terminal", "FIRST", "FOLLOW");
    printf("----------------------------------------\n");

    for (int i = 0; i < ntCount; i++) {
        char nt = nonTerms[i];
        char first[10] = "";
        char follow[10] = "";

        findFirst(first, nt);
        findFollow(follow, nt);

        char ntLabel[5];
        if (nt == 'R') strcpy(ntLabel, "E'");
        else if (nt == 'Y') strcpy(ntLabel, "T'");
        else sprintf(ntLabel, "%c", nt);

        printf("%-14s { ", ntLabel);
        for (int k = 0; first[k] != '\0'; k++) printf("%c ", first[k]);
        printf("}        { ");
        for (int k = 0; follow[k] != '\0'; k++) printf("%c ", follow[k]);
        printf("}\n");
    }
    printf("----------------------------------------\n");

    return 0;
}

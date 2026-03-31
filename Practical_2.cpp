#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct transitionTable {
    int crrState;
    char inputSymbol;
    int outState;
};

int validateString(struct transitionTable* Entries,
                   int initialState,
                   char acceptingState[],
                   int noOfAcceptingState,
                   char inputSymbol[],
                   char inputStr[]) {

    int currState = initialState;
    int inputSymbolLen = strlen(inputSymbol);

    for (int i = 0; i < strlen(inputStr); i++) {
        int pos = -1;

        for (int j = 0; j < inputSymbolLen; j++) {
            if (inputSymbol[j] == inputStr[i]) {
                pos = j;
                break;
            }
        }

        if (pos == -1)
            return 0;   // Invalid symbol

        currState = Entries[((currState - 1) * inputSymbolLen) + pos].outState;
        
    }

    for (int i = 0; i < noOfAcceptingState; i++) {
        if (currState == (acceptingState[i] - '0'))
            return 1;
    }

    return 0;
}

int main() {
    char inputStr[100];
    char *inputSymbol, *acceptingState;
    struct transitionTable* Entries;

    int noOfInputSymbol, noOfState, initialState, noOfAcceptingState;

    printf("Enter number of input symbol: ");
    scanf("%d", &noOfInputSymbol);

    // +1 for null terminator (IMPORTANT)
    inputSymbol = (char*)malloc((noOfInputSymbol + 1) * sizeof(char));

    for (int i = 0; i < noOfInputSymbol; i++) {
        printf("Enter the %d input Symbol : ", i + 1);
        scanf(" %c", &inputSymbol[i]);
    }
    inputSymbol[noOfInputSymbol] = '\0';

    printf("Enter number of state: ");
    scanf("%d", &noOfState);

    printf("Enter initial state: ");
    scanf("%d", &initialState);

    printf("Enter number of accepting state: ");
    scanf("%d", &noOfAcceptingState);

    acceptingState = (char*)malloc(noOfAcceptingState * sizeof(char));

    for (int i = 0; i < noOfAcceptingState; i++) {
        printf("Enter the %d accepting  State : ", i + 1);
        scanf(" %c", &acceptingState[i]);
    }

    int totalTableEntry = noOfInputSymbol * noOfState;
    Entries = (struct transitionTable*)malloc(totalTableEntry * sizeof(struct transitionTable));

    printf("Transition table:\n");

    int tableCounter = 0;
    for (int i = 0; i < noOfState; i++) {
        for (int j = 0; j < noOfInputSymbol; j++) {
            Entries[tableCounter].crrState = i + 1;
            Entries[tableCounter].inputSymbol = inputSymbol[j];

            printf("%d to %c -> ", i + 1, inputSymbol[j]);
            scanf("%d", &Entries[tableCounter].outState);

            tableCounter++;
        }
    }

    printf("Input string: ");
    scanf("%s", inputStr);

    if (validateString(Entries, initialState, acceptingState, noOfAcceptingState, inputSymbol, inputStr))
        printf("Valid string.\n");
    else
        printf("Invalid string.\n");

    free(inputSymbol);
    free(acceptingState);
    free(Entries);

    return 0;
}

#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;

#define MAX 10

string productions[MAX] = {
    "S=ABC",
    "S=D",
    "A=a",
    "A=e",
    "B=b",
    "B=e",
    "C=(S)",
    "C=c",
    "D=AC"
};

char first[10][10], follow[10][10];
int n = 9;

char nonTerminals[] = {'S','A','B','C','D'};
int ntCount = 5;

// map non-terminal ? index
int getIndex(char c){
    for(int i=0;i<ntCount;i++){
        if(nonTerminals[i]==c) return i;
    }
    return -1;
}

// add to set
void addToSet(char *set, char val) {
    if (!strchr(set, val)) {
        int len = strlen(set);
        set[len] = val;
        set[len + 1] = '\0';
    }
}

// FIRST function (corrected)
void findFirst(char c, int index) {

    if (!isupper(c)) {
        addToSet(first[index], c);
        return;
    }

    for (int i = 0; i < n; i++) {

        if (productions[i][0] == c) {

            bool epsilonFlag = true;

            for (int j = 2; j < productions[i].length(); j++) {

                char symbol = productions[i][j];

                if (!isupper(symbol)) {
                    addToSet(first[index], symbol);
                    epsilonFlag = false;
                    break;
                }

                int k = getIndex(symbol);

                for (int x = 0; first[k][x] != '\0'; x++) {
                    if (first[k][x] != 'e')
                        addToSet(first[index], first[k][x]);
                }

                if (!strchr(first[k], 'e')) {
                    epsilonFlag = false;
                    break;
                }
            }

            if (epsilonFlag)
                addToSet(first[index], 'e');
        }
    }
}

// FOLLOW function (corrected)
void findFollow(char c, int index) {

    if (c == 'S') {
        addToSet(follow[index], '$');
    }

    for (int i = 0; i < n; i++) {

        for (int j = 2; j < productions[i].length(); j++) {

            if (productions[i][j] == c) {

                bool epsilonFlag = true;

                // check all symbols after c
                for (int k = j + 1; k < productions[i].length(); k++) {

                    char next = productions[i][k];

                    if (!isupper(next)) {
                        addToSet(follow[index], next);
                        epsilonFlag = false;
                        break;
                    }

                    int nextIndex = getIndex(next);

                    for (int x = 0; first[nextIndex][x] != '\0'; x++) {
                        if (first[nextIndex][x] != 'e')
                            addToSet(follow[index], first[nextIndex][x]);
                    }

                    if (!strchr(first[nextIndex], 'e')) {
                        epsilonFlag = false;
                        break;
                    }
                }

                // if all remaining can produce e
                if (epsilonFlag) {
                    int lhsIndex = getIndex(productions[i][0]);
                    if (lhsIndex != index) {
                        for (int x = 0; follow[lhsIndex][x] != '\0'; x++) {
                            addToSet(follow[index], follow[lhsIndex][x]);
                        }
                    }
                }
            }
        }
    }
}
int main() {

    // initialize
    for (int i = 0; i < ntCount; i++) {
        first[i][0] = '\0';
        follow[i][0] = '\0';
    }

    // FIRST (run multiple times)
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < ntCount; j++) {
            findFirst(nonTerminals[j], j);
        }
    }

    // FOLLOW (run multiple times)
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < ntCount; j++) {
            findFollow(nonTerminals[j], j);
        }
    }

    // OUTPUT
    cout << "FIRST Sets:\n";
    for (int i = 0; i < ntCount; i++) {
        cout << "FIRST(" << nonTerminals[i] << ") = { ";
        for (int j = 0; first[i][j] != '\0'; j++) {
            if(first[i][j]=='e') cout<<"e ";
            else cout << first[i][j] << " ";
        }
        cout << "}\n";
    }

    cout << "\nFOLLOW Sets:\n";
    for (int i = 0; i < ntCount; i++) {
        cout << "FOLLOW(" << nonTerminals[i] << ") = { ";
        for (int j = 0; follow[i][j] != '\0'; j++) {
            cout << follow[i][j] << " ";
        }
        cout << "}\n";
    }

    return 0;
}

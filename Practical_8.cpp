#include <iostream>
#include <string>
using namespace std;

string input;
int i = 0;

// Forward declarations
void S();
void A();
void B();
void C();
void D();

void match(char c) {
    if (i < input.length() && input[i] == c) {
        i++;
    } else {
        cout << "Invalid string\n";
        exit(0);
    }
}

// S ? ABC | D
void S() {
    if (i < input.length() && 
       (input[i] == 'a' || input[i] == 'b' || input[i] == '(' || input[i] == 'c')) {
        A();
        B();
        C();
    } else {
        D();
    }
}

// A ? a | e
void A() {
    if (i < input.length() && input[i] == 'a') {
        match('a');
    }
}

// B ? b | e
void B() {
    if (i < input.length() && input[i] == 'b') {
        match('b');
    }
}

// C ? (S) | c
void C() {
    if (i < input.length() && input[i] == '(') {
        match('(');
        S();
        match(')');
    } else if (i < input.length() && input[i] == 'c') {
        match('c');
    } else {
        cout << "Invalid string\n";
        exit(0);
    }
}

// D ? AC
void D() {
    A();
    C();
}

int main() {
	while(1){

    cout << "\n\nEnter string: ";
    cin >> input;

    S();

    if (i == input.length()) {
        cout << "Valid string\n";
    } else {
        cout << "Invalid string\n";
    }
}
    return 0;
}

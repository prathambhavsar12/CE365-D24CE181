#include <bits/stdc++.h>
using namespace std;

int tempCount = 1;

// Check precedence
int precedence(char op) {
    if(op == '+' || op == '-') return 1;
    if(op == '*' || op == '/') return 2;
    return 0;
}

// Convert infix to postfix
string infixToPostfix(string exp) {
    stack<char> st;
    string postfix = "";

    for(int i = 0; i < exp.length(); i++) {
        char ch = exp[i];

        if(isdigit(ch)) {
            // handle multi-digit numbers
            while(i < exp.length() && isdigit(exp[i])) {
                postfix += exp[i];
                i++;
            }
            postfix += ' ';
            i--;
        }
        else if(ch == '(') {
            st.push(ch);
        }
        else if(ch == ')') {
            while(!st.empty() && st.top() != '(') {
                postfix += st.top();
                postfix += ' ';
                st.pop();
            }
            st.pop(); // remove '('
        }
        else if(ch=='+'||ch=='-'||ch=='*'||ch=='/') {
            while(!st.empty() && precedence(st.top()) >= precedence(ch)) {
                postfix += st.top();
                postfix += ' ';
                st.pop();
            }
            st.push(ch);
        }
    }

    while(!st.empty()) {
        postfix += st.top();
        postfix += ' ';
        st.pop();
    }

    return postfix;
}

// Generate quadruples
void generateQuadruple(string postfix) {
    stack<string> st;

    cout << "\nOperator\tOperand1\tOperand2\tResult\n";

    string token = "";

    for(int i = 0; i < postfix.length(); i++) {
        if(postfix[i] == ' ') {
            if(token != "") {
                st.push(token);
                token = "";
            }
            continue;
        }

        if(isdigit(postfix[i])) {
            token += postfix[i];
        }
        else {
            string op2 = st.top(); st.pop();
            string op1 = st.top(); st.pop();

            string temp = "t" + to_string(tempCount++);

            cout << postfix[i] << "\t\t"
                 << op1 << "\t\t"
                 << op2 << "\t\t"
                 << temp << endl;

            st.push(temp);
        }
    }
}

int main() {
    string exp;

    cout << "Enter expression: ";
    getline(cin, exp);

    string postfix = infixToPostfix(exp);

    generateQuadruple(postfix);

    return 0;
}

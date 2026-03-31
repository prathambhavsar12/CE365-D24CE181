#include <bits/stdc++.h>
using namespace std;

// Check if string is number
bool isNumber(string s) {
    for(char c : s)
        if(!isdigit(c)) return false;
    return true;
}

// Apply operation
string compute(string a, string b, char op) {
    int x = stoi(a);
    int y = stoi(b);

    if(op == '+') return to_string(x + y);
    if(op == '-') return to_string(x - y);
    if(op == '*') return to_string(x * y);
    if(op == '/') return to_string(x / y);

    return "";
}

// Precedence
int prec(char c) {
    if(c=='+'||c=='-') return 1;
    if(c=='*'||c=='/') return 2;
    return 0;
}

// Infix ? Postfix
vector<string> infixToPostfix(string exp) {
    stack<char> st;
    vector<string> output;

    for(int i=0;i<exp.size();i++) {
        if(exp[i]==' ') continue;

        if(isalnum(exp[i])) {
            string val="";
            while(i<exp.size() && isalnum(exp[i])) {
                val += exp[i];
                i++;
            }
            output.push_back(val);
            i--;
        }
        else if(exp[i]=='(') {
            st.push('(');
        }
        else if(exp[i]==')') {
            while(!st.empty() && st.top()!='(') {
                output.push_back(string(1, st.top()));
                st.pop();
            }
            st.pop();
        }
        else {
            while(!st.empty() && prec(st.top()) >= prec(exp[i])) {
                output.push_back(string(1, st.top()));
                st.pop();
            }
            st.push(exp[i]);
        }
    }

    while(!st.empty()) {
        output.push_back(string(1, st.top()));
        st.pop();
    }

    return output;
}

// Constant Folding
string constantFolding(vector<string> postfix) {
    stack<string> st;

    for(string token : postfix) {
        if(token=="+"||token=="-"||token=="*"||token=="/") {
            string b = st.top(); st.pop();
            string a = st.top(); st.pop();

            if(isNumber(a) && isNumber(b)) {
                st.push(compute(a,b,token[0]));
            } else {
                st.push(a + " " + token + " " + b);
            }
        } else {
            st.push(token);
        }
    }

    return st.top();
}

int main() {
    string exp;
    cout << "Enter expression: ";
    getline(cin, exp);

    vector<string> postfix = infixToPostfix(exp);

    string result = constantFolding(postfix);

    cout << "Optimized Expression: " << result << endl;

    return 0;
}

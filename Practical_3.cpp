#include <iostream>
#include <fstream>
#include <cctype>
#include <string>
using namespace std;

/* ---------- KEYWORDS ---------- */
string keywords[] = {
    "int", "char", "float", "double", "if", "else", "while", "for",
    "return", "void", "break", "continue", "long", "short", "signed",
    "unsigned", "struct", "union", "typedef", "static"
};
int keywordCount = 18;

/* ---------- SYMBOL TABLE ---------- */
string symbolTable[100];
int symbolCount = 0;

/* ---------- ERRORS ---------- */
string errorLexeme[100];
int errorLine[100];
int errorCount = 0;

/* ---------- FUNCTIONS ---------- */
bool isKeyword(string s) {
    for (int i = 0; i < keywordCount; i++)
        if (keywords[i] == s)
            return true;
    return false;
}

bool isOperator(char c) {
    string ops = "+-*/=%<>!";
    return ops.find(c) != string::npos;
}

bool isPunctuation(char c) {
    string punc = "();{},[]";
    return punc.find(c) != string::npos;
}

bool existsInSymbolTable(string id) {
    for (int i = 0; i < symbolCount; i++)
        if (symbolTable[i] == id)
            return true;
    return false;
}

int main() {
    ifstream file("input.c");
    if (!file) {
        cout << "Error opening file.\n";
        return 1;
    }

    string line;
    int lineNo = 0;
    int tokenCount = 0;
    bool inBlockComment = false;

    cout << "TOKENS\n";

    while (getline(file, line)) {
        lineNo++;
        int i = 0;

        while (i < line.length()) {

            if (inBlockComment) {
                if (line[i] == '*' && i + 1 < line.length() && line[i + 1] == '/') {
                    inBlockComment = false;
                    i += 2;
                } else i++;
                continue;
            }

            if (line[i] == '/' && i + 1 < line.length() && line[i + 1] == '/')
                break;

            if (line[i] == '/' && i + 1 < line.length() && line[i + 1] == '*') {
                inBlockComment = true;
                i += 2;
                continue;
            }

            if (isspace(line[i])) {
                i++;
                continue;
            }

            if (isalpha(line[i]) || line[i] == '_') {
                string word;
                while (i < line.length() && (isalnum(line[i]) || line[i] == '_'))
                    word += line[i++];

                if (isKeyword(word))
                    cout << "Keyword: " << word << endl;
                else {
                    cout << "Identifier: " << word << endl;
                    if (!existsInSymbolTable(word))
                        symbolTable[symbolCount++] = word;
                }
                tokenCount++;
            }

            else if (isdigit(line[i])) {
                string num;
                while (i < line.length() && isalnum(line[i]))
                    num += line[i++];

                bool valid = true;
                for (int k = 0; k < num.length(); k++) {
                    if (!isdigit(num[k])) {
                        valid = false;
                        break;
                    }
                }

                if (valid) {
                    cout << "Constant: " << num << endl;
                    tokenCount++;
                } else {
                    errorLexeme[errorCount] = num;
                    errorLine[errorCount++] = lineNo;
                }
            }

            else if (line[i] == '\'') {
                string chConst;
                chConst += line[i++];

                if (i < line.length())
                    chConst += line[i++];

                if (i < line.length() && line[i] == '\'') {
                    chConst += line[i++];
                    cout << "Constant: " << chConst << endl;
                    tokenCount++;
                } else {
                    errorLexeme[errorCount] = chConst;
                    errorLine[errorCount++] = lineNo;
                }
            }

            else if (isOperator(line[i])) {
                cout << "Operator: " << line[i] << endl;
                tokenCount++;
                i++;
            }

            else if (isPunctuation(line[i])) {
                cout << "Punctuation: " << line[i] << endl;
                tokenCount++;
                i++;
            }

            else {
                string err(1, line[i]);
                errorLexeme[errorCount] = err;
                errorLine[errorCount++] = lineNo;
                i++;
            }
        }
    }

    file.close();

    cout << "\nLEXICAL ERRORS\n";
    for (int i = 0; i < errorCount; i++)
        cout << "Line " << errorLine[i] << " : " << errorLexeme[i] << " invalid lexeme\n";

    cout << "\nSYMBOL TABLE ENTRIES\n";
    for (int i = 0; i < symbolCount; i++)
        cout << i + 1 << ") " << symbolTable[i] << endl;

    cout << "\nTotal Tokens: " << tokenCount << endl;

    return 0;
}

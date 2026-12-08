#include "lexer.h"
#include <vector>
#include <string>
#include <fstream>
#include <iostream>
using namespace std;


vector<Token> flow(const string& source) {
    ifstream file(source);
    vector<string> code;
    string line;
    while (getline(file, line)) {
        code.push_back(line);
    }
    file.close();

    vector<char> flow;

    for (const string& i : code) {
        string str = i;
        while (str.substr(0, 1) == " ") {
            str.erase(0, 1);
        }

        for (const char& c : str) {
            flow.push_back(c);
        }
    }

    vector<Token> tokenFlow;
    for (const char& c : flow) {
        Token token;
        switch (c) {
            case '0': case '1': case '2': case '3': case '4':
            case '5': case '6': case '7': case '8': case '9':
                token.type = "DIGIT";
                break;
            case '=': case '+': case '-': case '*': case '/':
            case '^': case '%': case '~': case '<': case '>':
                token.type = "OP";
                break;
            case ('\\'):
                token.type = "MIRROR";
                break;
            case (';'):
                token.type = "SEMICOLON";
                break;
            case ('{'):
                token.type = "L_FIGURE";
                break;
            case ('}'):
                token.type = "R_FIGURE";
                break;
            case ('('):
                token.type = "L_BRACKET";
                break;
            case (')'):
                token.type = "R_BRACKET";
                break;
            case ('['):
                token.type = "L_SQUARE";
                break;
            case (']'):
                token.type = "R_SQUARE";
                break;
            case (' '):
                token.type = "SPACE";
                break;
            case ('@'):
                token.type = "MACROS";
                break;
            case ('&'):
                token.type = "AMPERSAND";
                break;
            case ('|'):
                token.type = "V_BAR";
                break;
            case ('\''):
                token.type = "APOSTROPHE";
                break;
            case ('"'):
                token.type = "QUOTE";
                break;
            case (','):
                token.type = "COMMA";
                break;
            case ('.'):
                token.type = "POINT";
                break;
            case (':'):
                token.type = "COLON";
                break;
            case ('!'):
                token.type = "EXCLAMATION";
                break;
            case ('?'):
                token.type = "QUESTION";
                break;
            default:
                token.type = "CHAR";
                break;
        }
        token.value = c;
        tokenFlow.push_back(token);
    }

    return tokenFlow;
}


vector<Token> tokenize(const vector<Token>& flow) {
    vector<Token> structTokens;
    string stringConstructor;
    string opConstructor;
    for (const Token& token : flow) {
        if (token.type == "CHAR") {
            stringConstructor.append(token.value);
        } else if (token.type == "OP") {
            opConstructor.append(token.value);
        } else {
            if (!stringConstructor.empty()) {
                Token structToken;
                structToken.type = "ID"; // temp
                structToken.value = stringConstructor;
                stringConstructor.clear();

                structTokens.push_back(structToken);
            } else if (!opConstructor.empty()) {
                Token structToken;
                structToken.type = "OP"; // temp
                structToken.value = opConstructor;
                opConstructor.clear();

                structTokens.push_back(structToken);
            }
            structTokens.push_back(token);
        }
    }

    return structTokens;
}
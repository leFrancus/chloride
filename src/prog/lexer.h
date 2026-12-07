#pragma once
#include <string>
#include <vector>
using namespace std;


struct Token {
    string type;
    string value;
};

vector<Token> flow(const string& source);
vector<Token> tokenize(const vector<Token>& flow);
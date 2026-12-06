#include "lexer.h"
#include <vector>
#include <array>
#include <string>
#include <fstream>
#include <iostream>
using namespace std;

vector<array<string, 4>> tokenize(const string& source) {
    ifstream file(source);
    vector<string> code;
    string line;
    while (std::getline(file, line)) {
        code.push_back(line);
    }
    file.close();

    vector<array<string, 4>> tokens; // Type, Name, Content, Level

    for (const string& i : code) {
        if (i.substr(0, 8) == "function") {
            cout << "true" << endl; // Temp
        }
    }

    // Temp
    for (const string& i : code) {
        cout << i << endl;
    }
    return tokens;
}
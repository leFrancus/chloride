#include "src/prog/lexer.h"
#include "src/prog/parser.h"
#include <string>
#include <vector>
#include <iostream>
using namespace std;


int main() {
    string s;
    cin >> s;
    const vector<Token> charFlow = flow(s);
    const vector<Token> tokenFlow = tokenize(charFlow);
    const AST tree = build(tokenFlow);
    // Temp start
    for (const string& i : tree.procedures) {
        cout << i << endl;
    }
    // Temp end
    return 0;
}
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
    // Temp start
    for (const Token& i : tokenFlow) {
        cout << i.type << ' ' << i.value << endl;
    }
    // Temp end
    return 0;
}
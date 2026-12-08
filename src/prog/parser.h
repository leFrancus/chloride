#pragma once
#include <string>
#include <vector>
#include <array>
#include "lexer.h"
using namespace std;


struct AST {
    vector<string> procedures;
    vector<array<long, 2>> relations;
};
AST build(const vector<Token>&);
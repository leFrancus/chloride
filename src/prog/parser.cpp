#include <string>
#include <vector>
#include <set>
#include "lexer.h"
#include "parser.h"
#include <iostream>
using namespace std;


AST build(const vector<Token>& flow) {
    // Flags start
    bool isParsedSuccessfully = true;
    bool isFuncDeclare = false;
    bool isReturnTypeAwait = false;
    bool isInsideFunc = false;
    bool isAwaitReturn = false;
    bool isMacrosDeclare = false;
    bool isInsideMacros = false;
    bool isInsideString = false;
    // Flags end

    // Namespaces start
    string funcName;
    string toReturn;
    string macrosName;
    string macrosValue;
    // Namespaces end

    // Types array
    const set<string> typesSet = {
        "int", "float", "string",
        "logic", "array", "slice",
        "dict", "set", "file"
    };

    AST ast;
    for (const Token& token : flow) {
        if (token.type == "ID") {
            if (isReturnTypeAwait) {
                if (typesSet.find(token.value) == typesSet.end()) {
                    cerr << "Unknown type" << endl; // Temp error
                    isParsedSuccessfully = false;
                    break;
                }
                ast.procedures.push_back("declare function " + funcName + " returnable " + token.value);
                isInsideFunc = true;
                isFuncDeclare = false;
                isReturnTypeAwait = false;
            }
            if (isFuncDeclare) {
                funcName = token.value;
            } else if (isAwaitReturn) {
                toReturn.append(token.value);
            } else if (token.value == "function") {
                isFuncDeclare = true;
            } else if (token.value == "return" && isInsideFunc) {
                isAwaitReturn = true;
            } else if (token.value == "end") {
                if (isInsideFunc) {
                    ast.procedures.push_back("end function " + funcName);
                    funcName.clear();
                    isInsideFunc = false;
                }
            } else if (isMacrosDeclare) {
                macrosName = token.value;
                isMacrosDeclare = false;
                isInsideMacros = true;
            } else if (isInsideMacros) {
                macrosValue.append(token.value);
            }
        } else if (token.type == "DIGIT") {
            if (isAwaitReturn) {
                toReturn.append(token.value);
            } else if (isInsideMacros) {
                macrosValue.append(token.value);
            }
        } else if (token.type == "OP") {
            if (isFuncDeclare && token.value == "->") {
                isReturnTypeAwait = true;
            } else if (isInsideMacros) {
                macrosValue.append(token.value);
            }
        } else if (token.type == "MIRROR") {
            if (isAwaitReturn) {
                toReturn.append(token.value);
            } else if (isInsideMacros) {
                macrosValue.append(token.value);
            }
        } else if (token.type == "SEMICOLON") {
            if (isAwaitReturn) {
                ast.procedures.push_back(("function " + funcName + " return ").append(toReturn));
                toReturn.clear();
                isAwaitReturn = false;
            } else if (isInsideMacros) {
                ast.procedures.push_back(("macros " + macrosName + " do ").append(macrosValue));
                macrosName.clear();
                macrosValue.clear();
                isInsideMacros = false;
            }
        } else if (token.type == "L_FIGURE") {
            if (isAwaitReturn) {
                toReturn.append(token.value);
            } else if (isInsideMacros) {
                macrosValue.append(token.value);
            }
        } else if (token.type == "R_FIGURE") {
            if (isAwaitReturn) {
                toReturn.append(token.value);
            } else if (isInsideMacros) {
                macrosValue.append(token.value);
            }
        } else if (token.type == "L_BRACKET") {
            if (isAwaitReturn) {
                toReturn.append(token.value);
            } else if (isInsideMacros) {
                macrosValue.append(token.value);
            }
        } else if (token.type == "R_BRACKET") {
            if (isAwaitReturn) {
                toReturn.append(token.value);
            } else if (isInsideMacros) {
                macrosValue.append(token.value);
            }
        } else if (token.type == "L_SQUARE") {
            if (isAwaitReturn) {
                toReturn.append(token.value);
            } else if (isInsideMacros) {
                macrosValue.append(token.value);
            }
        } else if (token.type == "R_SQUARE") {
            if (isAwaitReturn) {
                toReturn.append(token.value);
            } else if (isInsideMacros) {
                macrosValue.append(token.value);
            }
        } else if (token.type == "SPACE") {
            if (isInsideString) {
                if (isAwaitReturn) {
                    toReturn.append(token.value);
                } else if (isInsideMacros) {
                    macrosValue.append(token.value);
                }
            }
        } else if (token.type == "MACROS") {
            isMacrosDeclare = true;
        } else if (token.type == "AMPERSAND") {
            if (isAwaitReturn) {
                toReturn.append(token.value);
            } else if (isInsideMacros) {
                macrosValue.append(token.value);
            }
        } else if (token.type == "V_BAR") {
            if (isAwaitReturn) {
                toReturn.append(token.value);
            } else if (isInsideMacros) {
                macrosValue.append(token.value);
            }
        } else if (token.type == "APOSTROPHE") {
            if (isAwaitReturn) {
                toReturn.append(token.value);
            } else if (isInsideMacros) {
                macrosValue.append(token.value);
            }
        } else if (token.type == "QUOTE") {
            if (isAwaitReturn) {
                toReturn.append(token.value);
            } else if (isInsideMacros) {
                macrosValue.append(token.value);
            }
            if (!isInsideString) {
                isInsideString = true;
            } else {
                isInsideString = false;
            }
        } else if (token.type == "COMMA") {
            if (isAwaitReturn) {
                toReturn.append(token.value);
            } else if (isInsideMacros) {
                macrosValue.append(token.value);
            }
        } else if (token.type == "POINT") {
            if (isAwaitReturn) {
                toReturn.append(token.value);
            } else if (isInsideMacros) {
                macrosValue.append(token.value);
            }
        } else if (token.type == "COLON") {
            if (isAwaitReturn) {
                toReturn.append(token.value);
            } else if (isInsideMacros) {
                macrosValue.append(token.value);
            }
        } else if (token.type == "EXCLAMATION") {
            if (isAwaitReturn) {
                toReturn.append(token.value);
            } else if (isInsideMacros) {
                macrosValue.append(token.value);
            }
        } else if (token.type == "QUESTION") {
            if (isAwaitReturn) {
                toReturn.append(token.value);
            } else if (isInsideMacros) {
                macrosValue.append(token.value);
            }
        }
    }
    if (isParsedSuccessfully) {
        return ast;
    }
    const AST t;
    return t;
}

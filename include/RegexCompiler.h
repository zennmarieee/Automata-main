#ifndef REGEX_COMPILER_H
#define REGEX_COMPILER_H

#include "NFA.h"
#include <string>
#include <stack>

class RegexCompiler {
public:
    static NFA compile(const std::string& regex);
    
private:
    static int precedence(char op);
    static std::string infixToPostfix(const std::string& regex);
    static NFA charNFA(char c);
    static NFA unionNFA(const NFA& a, const NFA& b);
    static NFA concatNFA(const NFA& a, const NFA& b);
    static NFA kleeneStarNFA(const NFA& a);
    static NFA plusNFA(const NFA& a);
    static NFA questionNFA(const NFA& a);
};

#endif // REGEX_COMPILER_H


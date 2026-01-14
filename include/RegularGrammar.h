#ifndef REGULAR_GRAMMAR_H
#define REGULAR_GRAMMAR_H

#include "DFA.h"
#include <string>
#include <vector>
#include <set>

class RegularGrammar {
public:
    struct Production {
        char nonterminal;
        std::string rhs;  // Right-hand side (terminal + optional nonterminal)
        
        Production(char nt, const std::string& r) : nonterminal(nt), rhs(r) {}
    };
    
    RegularGrammar();
    
    void addProduction(char nonterminal, const std::string& rhs);
    void generateFromDFA(const DFA& dfa);
    
    void print() const;
    std::vector<std::string> generateStrings(int maxLength, int maxCount = 10) const;
    
private:
    std::vector<Production> productions;
    char startSymbol;
    std::set<char> nonterminals;
    std::set<char> terminals;
    
    void generateStringsRecursive(char symbol, std::string current, 
                                   int maxLength, std::vector<std::string>& results,
                                   int& count, int maxCount) const;
};

#endif // REGULAR_GRAMMAR_H


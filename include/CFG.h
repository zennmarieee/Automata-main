#ifndef CFG_H
#define CFG_H

#include <string>
#include <vector>
#include <map>
#include <set>

// Production rule: A -> α (where A is nonterminal, α is string of terminals/nonterminals)
struct Production {
    char nonterminal;           // Left-hand side (nonterminal)
    std::string rightHandSide; // Right-hand side (terminals and/or nonterminals)
    
    Production(char nt, const std::string& rhs) : nonterminal(nt), rightHandSide(rhs) {}
};

// Context-Free Grammar class
class CFG {
public:
    CFG();
    
    // Add a production rule: A -> α
    void addProduction(char nonterminal, const std::string& rightHandSide);
    
    // Get all productions for a nonterminal
    std::vector<Production> getProductions(char nonterminal) const;
    
    // Get all nonterminals
    std::set<char> getNonterminals() const;
    
    // Get all terminals
    std::set<char> getTerminals() const;
    
    // Set start symbol
    void setStartSymbol(char start);
    char getStartSymbol() const;
    
    // Print grammar
    void print() const;
    
    // Create RNA Secondary Structure CFG
    static CFG createRNASecondaryStructure();

private:
    std::map<char, std::vector<Production>> productions; // nonterminal -> list of productions
    std::set<char> nonterminals;
    std::set<char> terminals;
    char startSymbol;
    
    void extractTerminals();
};

#endif // CFG_H


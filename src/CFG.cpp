#include "../include/CFG.h"
#include <iostream>
#include <algorithm>
#include <cctype>

// Constructor
CFG::CFG() : startSymbol('S') {
}

// Add a production rule: A -> α
void CFG::addProduction(char nonterminal, const std::string& rightHandSide) {
    productions[nonterminal].push_back(Production(nonterminal, rightHandSide));
    nonterminals.insert(nonterminal);
    extractTerminals();
}

// Get all productions for a nonterminal
std::vector<Production> CFG::getProductions(char nonterminal) const {
    auto it = productions.find(nonterminal);
    if (it != productions.end()) {
        return it->second;
    }
    return std::vector<Production>();
}

// Get all nonterminals
std::set<char> CFG::getNonterminals() const {
    return nonterminals;
}

// Get all terminals
std::set<char> CFG::getTerminals() const {
    return terminals;
}

// Set start symbol
void CFG::setStartSymbol(char start) {
    startSymbol = start;
    nonterminals.insert(start);
}

// Get start symbol
char CFG::getStartSymbol() const {
    return startSymbol;
}

// Extract terminals from productions
void CFG::extractTerminals() {
    terminals.clear();
    for (const auto& pair : productions) {
        for (const auto& prod : pair.second) {
            for (char c : prod.rightHandSide) {
                // If it's not a nonterminal and not whitespace, it's a terminal
                if (nonterminals.find(c) == nonterminals.end() && c != ' ' && c != '\0') {
                    terminals.insert(c);
                }
            }
        }
    }
}

// Print grammar
void CFG::print() const {
    std::cout << "\n=== CONTEXT-FREE GRAMMAR (CFG) ===\n";
    std::cout << "Start Symbol: " << startSymbol << "\n\n";
    std::cout << "Production Rules:\n";
    
    // Print start symbol productions first
    auto startProds = productions.find(startSymbol);
    if (startProds != productions.end()) {
        for (size_t i = 0; i < startProds->second.size(); ++i) {
            const auto& prod = startProds->second[i];
            std::cout << "  " << prod.nonterminal << " -> ";
            if (prod.rightHandSide.empty()) {
                std::cout << "ε";
            } else {
                std::cout << prod.rightHandSide;
            }
            if (i < startProds->second.size() - 1) {
                std::cout << " |";
            }
            std::cout << "\n";
        }
    }
    
    // Print other productions
    for (const auto& pair : productions) {
        if (pair.first == startSymbol) continue;
        
        std::cout << "  " << pair.first << " -> ";
        for (size_t i = 0; i < pair.second.size(); ++i) {
            const auto& prod = pair.second[i];
            if (prod.rightHandSide.empty()) {
                std::cout << "ε";
            } else {
                std::cout << prod.rightHandSide;
            }
            if (i < pair.second.size() - 1) {
                std::cout << " | ";
            }
        }
        std::cout << "\n";
    }
    
    std::cout << "\nNonterminals: {";
    bool first = true;
    for (char nt : nonterminals) {
        if (!first) std::cout << ", ";
        std::cout << nt;
        first = false;
    }
    std::cout << "}\n";
    
    std::cout << "Terminals: {";
    first = true;
    for (char t : terminals) {
        if (!first) std::cout << ", ";
        std::cout << t;
        first = false;
    }
    std::cout << "}\n";
}

// Create RNA Secondary Structure CFG
CFG CFG::createRNASecondaryStructure() {
    CFG cfg;
    cfg.setStartSymbol('S');
    
    // RNA Secondary Structure CFG
    // S -> A S U | G S C | A U | G C | ε
    // This allows nested base pairs: A-U and G-C
    
    cfg.addProduction('S', "ASU");  // Nested: A pairs with U
    cfg.addProduction('S', "GSC"); // Nested: G pairs with C
    cfg.addProduction('S', "AU");  // Simple pair: A-U
    cfg.addProduction('S', "GC");  // Simple pair: G-C
    cfg.addProduction('S', "");    // Empty (epsilon)
    
    return cfg;
}


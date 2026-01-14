#include "../include/CFGToPDA.h"
#include "../include/CFG.h"
#include "../include/PushdownAutomaton.h"
#include <iostream>
#include <algorithm>
#include <iomanip>

// Convert CFG to PDA
PushdownAutomaton CFGToPDA::convert(const CFG& cfg) {
    PushdownAutomaton pda;
    
    // Standard CFG to PDA conversion algorithm
    // States: q0 (start), q1 (loop), q2 (accepting)
    int q0 = pda.getStartState();
    int q1 = pda.addState(false);
    int q2 = pda.addState(true);
    
    char startSymbol = cfg.getStartSymbol();
    char Z = pda.getStartStackSymbol(); // Bottom marker
    
    // Step 1: Initialize with start symbol
    // Push bottom marker then start symbol so S is on top after push
    // (q0, ε, Z) -> (q1, ZS)
    std::string initStack;
    initStack += Z;
    initStack += startSymbol;
    pda.addTransition(q0, '\0', Z, q1, initStack);
    
    // Step 2: For each production A -> α, add (q1, ε, A) -> (q1, α)
    // Note: Push in reverse order (rightmost symbol on top)
    for (char nonterminal : cfg.getNonterminals()) {
        auto productions = cfg.getProductions(nonterminal);
        for (const auto& prod : productions) {
            std::string rhs = prod.rightHandSide;
            // Reverse the right-hand side for stack (rightmost on top)
            std::reverse(rhs.begin(), rhs.end());
            
            if (rhs.empty()) {
                // Epsilon production: A -> ε
                pda.addTransition(q1, '\0', nonterminal, q1, "");
            } else {
                pda.addTransition(q1, '\0', nonterminal, q1, rhs);
            }
        }
    }
    
    // Step 3: For each terminal a, add (q1, a, a) -> (q1, ε)
    for (char terminal : cfg.getTerminals()) {
        pda.addTransition(q1, terminal, terminal, q1, "");
    }
    
    // Step 4: Accept with empty stack
    // (q1, ε, Z) -> (q2, ε)
    pda.addTransition(q1, '\0', Z, q2, "");
    
    return pda;
}

std::vector<TransitionEntry> CFGToPDA::generateTransitionTable(const PushdownAutomaton& pda) {
    std::vector<TransitionEntry> table;
    
    const auto& transitions = pda.getAllTransitions();
    for (const auto& trans : transitions) {
        table.emplace_back(
            trans.fromState,
            trans.inputSymbol,
            trans.stackTop,
            trans.toState,
            trans.stackPush
        );
    }
    
    return table;
}

void CFGToPDA::printTransitionTable(const std::vector<TransitionEntry>& table) {
    if (table.empty()) {
        std::cout << "\nTransition table is empty.\n";
        return;
    }
    
    std::cout << "\n=== TRANSITION TABLE ===\n";
    std::cout << std::left;
    std::cout << std::setw(10) << "State" 
              << std::setw(10) << "Input" 
              << std::setw(12) << "Stack Top" 
              << std::setw(12) << "Next State" 
              << std::setw(15) << "Stack Push" << "\n";
    std::cout << std::string(60, '-') << "\n";
    
    for (const auto& entry : table) {
        std::cout << std::setw(10) << entry.state;
        
        if (entry.input == '\0') {
            std::cout << std::setw(10) << "ε";
        } else {
            std::cout << std::setw(10) << entry.input;
        }
        
        if (entry.stackTop == '\0') {
            std::cout << std::setw(12) << "ε";
        } else {
            std::cout << std::setw(12) << entry.stackTop;
        }
        
        std::cout << std::setw(12) << entry.nextState;
        
        if (entry.stackPush.empty()) {
            std::cout << std::setw(15) << "ε";
        } else {
            std::cout << std::setw(15) << entry.stackPush;
        }
        std::cout << "\n";
    }
}

PushdownAutomaton CFGToPDA::convertRNACFG() {
    CFG rnaCFG = CFG::createRNASecondaryStructure();
    return convert(rnaCFG);
}

bool CFGToPDA::isTerminal(char c) {
    // Terminals are typically lowercase or specific symbols
    // Nonterminals are typically uppercase
    return std::islower(c) || c == 'A' || c == 'T' || c == 'G' || c == 'C' || c == 'U';
}

bool CFGToPDA::isNonterminal(char c) {
    return std::isupper(c) && c != 'A' && c != 'T' && c != 'G' && c != 'C' && c != 'U';
}


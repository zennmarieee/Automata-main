#ifndef CFG_TO_PDA_H
#define CFG_TO_PDA_H

#include "CFG.h"
#include "PushdownAutomaton.h"
#include <vector>
#include <string>

// Transition table entry
struct TransitionEntry {
    int state;
    char input;
    char stackTop;
    int nextState;
    std::string stackPush;
    
    TransitionEntry(int s, char i, char st, int ns, const std::string& sp)
        : state(s), input(i), stackTop(st), nextState(ns), stackPush(sp) {}
};

class CFGToPDA {
public:
    // Convert CFG to PDA using standard algorithm
    static PushdownAutomaton convert(const CFG& cfg);
    
    // Generate transition table from PDA
    static std::vector<TransitionEntry> generateTransitionTable(const PushdownAutomaton& pda);
    
    // Print transition table
    static void printTransitionTable(const std::vector<TransitionEntry>& table);
    
    // Convert RNA Secondary Structure CFG to PDA
    static PushdownAutomaton convertRNACFG();

private:
    // Helper: Check if character is terminal
    static bool isTerminal(char c);
    
    // Helper: Check if character is nonterminal
    static bool isNonterminal(char c);
};

#endif // CFG_TO_PDA_H


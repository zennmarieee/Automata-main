#include "../include/DFA.h"
#include <iostream>
#include <sstream>

// Constructor
DFA::DFA() {
    startState = addState(false);
}
// Destructor
DFA::~DFA() {}

// Add a new state; returns its ID
int DFA::addState(bool accepting) {
    int id = states.size();
    states.emplace_back(id, accepting);
    return id;
}

// Set whether a state is accepting
void DFA::setAccepting(int stateId, bool accepting) {
    if (stateId >= 0 && stateId < states.size()) {
        states[stateId].isAccepting = accepting;
    }
}

// Check if a state is accepting
bool DFA::isAccepting(int stateId) const {
    if (stateId >= 0 && stateId < states.size()) {
        return states[stateId].isAccepting;
    }
    return false;
}

// Add a transition
void DFA::addTransition(int from, int to, char symbol) {
    if (from >= 0 && from < states.size()) {
        states[from].transitions[symbol] = to;
    }
}

//  Get transition for a given state and symbol
int DFA::getTransition(int from, char symbol) const {
    if (from >= 0 && from < states.size()) {
        auto it = states[from].transitions.find(symbol);
        if (it != states[from].transitions.end()) {
            return it->second;
        }
    }
    return -1;  // No transition
}

// Check if the DFA matches the input string
bool DFA::matches(const std::string& input) const {
    int currentState = startState;
    
    for (char c : input) {
        int nextState = getTransition(currentState, c);
        if (nextState == -1) {
            return false;  // Dead state
        }
        currentState = nextState;
    }
    
    return isAccepting(currentState);
}

// Print DFA details
void DFA::print() const {
    std::cout << "DFA States:\n";
    for (const auto& state : states) {
        std::cout << "  State " << state.id;
        if (state.isAccepting) std::cout << " [ACCEPTING]";
        if (state.id == startState) std::cout << " [START]";
        std::cout << "\n";
        
        for (const auto& trans : state.transitions) {
            std::cout << "    --" << trans.first << "--> " << trans.second << "\n";
        }
    }
}
// Generate Graphviz DOT representation
std::string DFA::getGraphviz() const {
    std::ostringstream oss;
    oss << "digraph DFA {\n";
    oss << "  rankdir=LR;\n";
    oss << "  node [shape=circle];\n";
    
    // Start state
    oss << "  start [shape=point];\n";
    oss << "  start -> " << startState << ";\n";
    
    // States
    for (const auto& state : states) {
        oss << "  " << state.id;
        if (state.isAccepting) {
            oss << " [shape=doublecircle]";
        }
        oss << ";\n";
    }
    
    // Transitions
    for (const auto& state : states) {
        for (const auto& trans : state.transitions) {
            oss << "  " << state.id << " -> " << trans.second 
                << " [label=\"" << trans.first << "\"];\n";
        }
    }
    
    oss << "}\n";
    return oss.str();
}


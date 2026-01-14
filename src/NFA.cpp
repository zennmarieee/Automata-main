#include "../include/NFA.h"
#include <iostream>
#include <queue>
#include <sstream>

// Constructor
NFA::NFA() {
    startState = addState(false);
}
// Destructor
NFA::~NFA() {}

// Add a new state; returns its ID
int NFA::addState(bool accepting) {
    int id = states.size();
    states.emplace_back(id, accepting);
    return id;
}

// Set whether a state is accepting
void NFA::setAccepting(int stateId, bool accepting) {
    if (stateId >= 0 && stateId < states.size()) {
        states[stateId].isAccepting = accepting;
    }
}

// Check if a state is accepting
bool NFA::isAccepting(int stateId) const {
    if (stateId >= 0 && stateId < states.size()) {
        return states[stateId].isAccepting;
    }
    return false;
}

// Add a transition
void NFA::addTransition(int from, int to, char symbol) {
    transitions.emplace_back(from, to, symbol);
    buildTransitionMap();
}

// Add an epsilon transition
void NFA::addEpsilonTransition(int from, int to) {
    transitions.emplace_back(from, to, '\0');
    buildTransitionMap();
}

// Build the transition map for efficient access
void NFA::buildTransitionMap() {
    transitionMap.clear();
    for (const auto& trans : transitions) {
        transitionMap[trans.from].push_back(trans);
    }
}

// Compute epsilon closure for a single state
std::set<int> NFA::epsilonClosureSingle(int state) const {
    std::set<int> closure;
    std::queue<int> q;
    q.push(state);
    closure.insert(state);
    
    while (!q.empty()) {
        int current = q.front();
        q.pop();
        
        auto it = transitionMap.find(current);
        if (it != transitionMap.end()) {
            for (const auto& trans : it->second) {
                if (trans.symbol == '\0' && closure.find(trans.to) == closure.end()) {
                    closure.insert(trans.to);
                    q.push(trans.to);
                }
            }
        }
    }
    
    return closure;
}

// Compute epsilon closure for a set of states
std::set<int> NFA::epsilonClosure(const std::set<int>& states) const {
    std::set<int> closure;
    for (int state : states) {
        std::set<int> singleClosure = epsilonClosureSingle(state);
        closure.insert(singleClosure.begin(), singleClosure.end());
    }
    return closure;
}

// Move from a set of states on a given symbol
std::set<int> NFA::move(const std::set<int>& states, char symbol) const {
    std::set<int> result;
    for (int state : states) {
        auto it = transitionMap.find(state);
        if (it != transitionMap.end()) {
            for (const auto& trans : it->second) {
                if (trans.symbol == symbol) {
                    result.insert(trans.to);
                }
            }
        }
    }
    return result;
}

// Check if the NFA matches the input string
bool NFA::matches(const std::string& input) const {
    std::set<int> currentStates = epsilonClosureSingle(startState);
    
    for (char c : input) {
        std::set<int> nextStates = move(currentStates, c);
        currentStates = epsilonClosure(nextStates);
    }
    
    for (int state : currentStates) {
        if (isAccepting(state)) {
            return true;
        }
    }
    return false;
}

// Print NFA details
void NFA::print() const {
    std::cout << "NFA States:\n";
    for (const auto& state : states) {
        std::cout << "  State " << state.id;
        if (state.isAccepting) std::cout << " [ACCEPTING]";
        if (state.id == startState) std::cout << " [START]";
        std::cout << "\n";
    }
    
    std::cout << "\nTransitions:\n";
    for (const auto& trans : transitions) {
        std::cout << "  " << trans.from << " --";
        if (trans.symbol == '\0') {
            std::cout << "ε";
        } else {
            std::cout << trans.symbol;
        }
        std::cout << "--> " << trans.to << "\n";
    }
}

// Generate Graphviz DOT representation
std::string NFA::getGraphviz() const {
    std::ostringstream oss;
    oss << "digraph NFA {\n";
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
    for (const auto& trans : transitions) {
        oss << "  " << trans.from << " -> " << trans.to << " [label=\"";
        if (trans.symbol == '\0') {
            oss << "ε";
        } else {
            oss << trans.symbol;
        }
        oss << "\"];\n";
    }
    
    oss << "}\n";
    return oss.str();
}


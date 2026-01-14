#include "../include/PushdownAutomaton.h"
#include <iostream>
#include <queue>
#include <algorithm>
#include <sstream>

// Constructor and Destructor
PushdownAutomaton::PushdownAutomaton() {
    startState = addState(false);
    startStackSymbol = 'Z';  // Bottom of stack marker
}

// Destructor
PushdownAutomaton::~PushdownAutomaton() {}

// State management
int PushdownAutomaton::addState(bool accepting) {
    int id = states.size();
    states.push_back(accepting);
    return id;
}

// Set whether a state is accepting
void PushdownAutomaton::setAccepting(int stateId, bool accepting) {
    if (stateId >= 0 && stateId < states.size()) {
        states[stateId] = accepting;
    }
}

// Check if a state is accepting
bool PushdownAutomaton::isAccepting(int stateId) const {
    if (stateId >= 0 && stateId < states.size()) {
        return states[stateId];
    }
    return false;
}

// Transition management
void PushdownAutomaton::addTransition(int from, char input, char stackTop, 
                                       int to, const std::string& stackPush) {
    transitions.emplace_back(from, input, stackTop, to, stackPush);
}

// Get all transitions matching current state, input symbol, and stack top
std::vector<PushdownAutomaton::Transition> PushdownAutomaton::getTransitions(
    int state, char input, char stackTop) const {
    
    std::vector<Transition> result;
    for (const auto& trans : transitions) {
        // Check state matches
        if (trans.fromState != state) {
            continue;
        }
        
        // Check input: transition with epsilon input matches any input (or empty)
        // Transition with specific input only matches that input
        bool inputMatches = false;
        if (trans.inputSymbol == '\0') {
            // Epsilon transition - matches any input (including empty)
            inputMatches = true;
        } else {
            // Specific input symbol - must match exactly
            inputMatches = (trans.inputSymbol == input);
        }
        
        // Check stack: transition with epsilon stack matches any stack top (or empty)
        // Transition with specific stack top only matches that stack top
        bool stackMatches = false;
        if (trans.stackTop == '\0') {
            // Epsilon stack - matches any stack top (including empty)
            stackMatches = true;
        } else {
            // Specific stack symbol - must match exactly
            stackMatches = (trans.stackTop == stackTop);
        }
        
        if (inputMatches && stackMatches) {
            result.push_back(trans);
        }
    }
    return result;
}

// PDA operations
bool PushdownAutomaton::accepts(const std::string& input) const {
    Configuration initial;
    initial.state = startState;
    initial.input = input;
    initial.stack = std::string(1, startStackSymbol);
    initial.path = "q" + std::to_string(startState);
    
    std::set<Configuration> visited;
    return acceptsRecursive(initial, visited);
}

// Recursive helper for acceptance checking
bool PushdownAutomaton::acceptsRecursive(const Configuration& config, 
                                         std::set<Configuration>& visited) const {
    // Check if we've seen this configuration before (avoid infinite loops)
    if (visited.find(config) != visited.end()) {
        return false;
    }
    visited.insert(config);
    
    // Check for acceptance: accepting state, empty input, and (empty stack OR only start symbol)
    if (config.input.empty() && isAccepting(config.state)) {
        if (config.stack.empty() || config.stack == std::string(1, startStackSymbol)) {
            return true;
        }
    }
    
    // Get current input symbol (epsilon if empty)
    char currentInput = config.input.empty() ? '\0' : config.input[0];
    
    // Get current stack top (epsilon if empty)
    char currentStackTop = config.stack.empty() ? '\0' : config.stack.back();
    
    // Get all possible transitions
    std::vector<Transition> possibleTrans = getTransitions(config.state, currentInput, currentStackTop);
    
    // Try each possible transition
    for (const auto& trans : possibleTrans) {
        // Create next configuration
        Configuration next = config;
        
        // Update state
        next.state = trans.toState;
        
        // Update input: consume symbol if transition uses input
        if (trans.inputSymbol != '\0' && !next.input.empty()) {
            next.input = next.input.substr(1);
        }
        
        // Update stack: pop if transition specifies a stack symbol
        if (trans.stackTop != '\0' && !next.stack.empty()) {
            next.stack.pop_back();
        }
        
        // Push new symbols onto stack in the given order.
        // The CFG->PDA conversion already arranged RHS for correct top-of-stack.
        for (char ch : trans.stackPush) {
            if (ch != '\0') {
                next.stack.push_back(ch);
            }
        }
        
        // Update path for debugging
        next.path += " -> q" + std::to_string(next.state);
        
        // Recursively check if this path leads to acceptance
        if (acceptsRecursive(next, visited)) {
            return true;
        }
    }
    
    return false;
}

// Visualization
void PushdownAutomaton::print() const {
    std::cout << "Pushdown Automaton:\n";
    std::cout << "Start State: q" << startState << "\n";
    std::cout << "Start Stack Symbol: " << startStackSymbol << "\n\n";
    
    // States
    std::cout << "States:\n";
    for (size_t i = 0; i < states.size(); ++i) {
        std::cout << "  q" << i;
        if (states[i]) std::cout << " [ACCEPTING]";
        std::cout << "\n";
    }
    
    //  Transitions
    std::cout << "\nTransitions:\n";
    for (const auto& trans : transitions) {
        std::cout << "  (q" << trans.fromState << ", ";
        if (trans.inputSymbol == '\0') {
            std::cout << "ε";
        } else {
            std::cout << trans.inputSymbol;
        }
        std::cout << ", " << (trans.stackTop == '\0' ? "ε" : std::string(1, trans.stackTop));
        std::cout << ") -> (q" << trans.toState << ", ";
        if (trans.stackPush.empty()) {
            std::cout << "ε";
        } else {
            std::cout << trans.stackPush;
        }
        std::cout << ")\n";
    }
}

// Generate Graphviz representation
std::string PushdownAutomaton::getGraphviz() const {
    std::ostringstream oss;
    oss << "digraph PDA {\n";
    oss << "  rankdir=LR;\n";
    oss << "  node [shape=circle];\n";
    
    // Start state
    oss << "  start [shape=point];\n";
    oss << "  start -> " << startState << ";\n";
    
    // States
    for (size_t i = 0; i < states.size(); ++i) {
        oss << "  " << i;
        if (states[i]) {
            oss << " [shape=doublecircle]";
        }
        oss << ";\n";
    }
    
    // Transitions
    for (const auto& trans : transitions) {
        oss << "  " << trans.fromState << " -> " << trans.toState << " [label=\"";
        
        // Input symbol
        if (trans.inputSymbol == '\0') {
            oss << "ε";
        } else {
            oss << trans.inputSymbol;
        }
        
        oss << ", ";
        
        // Stack top
        if (trans.stackTop == '\0') {
            oss << "ε";
        } else {
            oss << trans.stackTop;
        }
        
        oss << " / ";
        
        // Stack push
        if (trans.stackPush.empty()) {
            oss << "ε";
        } else {
            oss << trans.stackPush;
        }
        
        oss << "\"];\n";
    }
    
    oss << "}\n";
    return oss.str();
}


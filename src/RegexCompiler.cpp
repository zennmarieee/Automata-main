#include "../include/RegexCompiler.h"
#include <algorithm>
#include <cctype>
#include <map>

// Compile a regular expression into an NFA
NFA RegexCompiler::compile(const std::string& regex) {
    if (regex.empty()) {
        NFA nfa;
        nfa.setAccepting(nfa.getStartState(), true);
        return nfa;
    }
    
    std::string postfix = infixToPostfix(regex);
    std::stack<NFA> nfaStack;
    
    for (char c : postfix) {
        if (c == '.') {
            // Concatenation
            if (nfaStack.size() < 2) continue;
            NFA b = nfaStack.top(); nfaStack.pop();
            NFA a = nfaStack.top(); nfaStack.pop();
            nfaStack.push(concatNFA(a, b));
        } else if (c == '|') {
            // Union
            if (nfaStack.size() < 2) continue;
            NFA b = nfaStack.top(); nfaStack.pop();
            NFA a = nfaStack.top(); nfaStack.pop();
            nfaStack.push(unionNFA(a, b));
        } else if (c == '*') {
            // Kleene star
            if (nfaStack.empty()) continue;
            NFA a = nfaStack.top(); nfaStack.pop();
            nfaStack.push(kleeneStarNFA(a));
        } else if (c == '+') {
            // Plus (one or more)
            if (nfaStack.empty()) continue;
            NFA a = nfaStack.top(); nfaStack.pop();
            nfaStack.push(plusNFA(a));
        } else if (c == '?') {
            // Question (zero or one)
            if (nfaStack.empty()) continue;
            NFA a = nfaStack.top(); nfaStack.pop();
            nfaStack.push(questionNFA(a));
        } else {
            // Character
            nfaStack.push(charNFA(c));
        }
    }
    
    if (nfaStack.empty()) {
        NFA empty;
        empty.setAccepting(empty.getStartState(), true);
        return empty;
    }
    
    return nfaStack.top();
}

// Get operator precedence
int RegexCompiler::precedence(char op) {
    switch (op) {
        case '*': case '+': case '?': return 3;
        case '.': return 2;
        case '|': return 1;
        default: return 0;
    }
}

// Convert infix regex to postfix
std::string RegexCompiler::infixToPostfix(const std::string& regex) {
    std::string postfix;
    std::stack<char> opStack;
    for (size_t i = 0; i < regex.length(); ++i) {
        char c = regex[i];
        
        if (std::isalnum(c) || c == ' ') {
            postfix += c;
        } else if (c == '(') {
            opStack.push(c);
        } else if (c == ')') {
            while (!opStack.empty() && opStack.top() != '(') {
                postfix += opStack.top();
                opStack.pop();
            }
            if (!opStack.empty()) opStack.pop();
        } else if (c == '*' || c == '+' || c == '?' || c == '|' || c == '.') {
            while (!opStack.empty() && opStack.top() != '(' &&
                   precedence(opStack.top()) >= precedence(c)) {
                postfix += opStack.top();
                opStack.pop();
            }
            opStack.push(c);
        }
        
        // Add implicit concatenation
        if (i < regex.length() - 1) {
            char next = regex[i + 1];
            if ((std::isalnum(c) || c == ')' || c == '*' || c == '+' || c == '?') &&
                (std::isalnum(next) || next == '(')) {
                while (!opStack.empty() && opStack.top() != '(' &&
                       precedence(opStack.top()) >= precedence('.')) {
                    postfix += opStack.top();
                    opStack.pop();
                }
                opStack.push('.');
            }
        }
    }
    
    while (!opStack.empty()) {
        postfix += opStack.top();
        opStack.pop();
    }
    
    return postfix;
}

// Create NFA for a single character
NFA RegexCompiler::charNFA(char c) {
    NFA nfa;
    int start = nfa.getStartState();
    int end = nfa.addState(true);
    nfa.addTransition(start, end, c);
    return nfa;
}

// Create union of two NFAs
NFA RegexCompiler::unionNFA(const NFA& a, const NFA& b) {
    NFA nfa;
    int newStart = nfa.getStartState();
    int newEnd = nfa.addState(true);
    
    // Copy states and transitions from a
    std::map<int, int> aStateMap;
    for (const auto& state : a.getStates()) {
        int newId = nfa.addState(state.isAccepting);
        aStateMap[state.id] = newId;
    }
    
    for (const auto& trans : a.getTransitions()) {
        nfa.addTransition(aStateMap[trans.from], aStateMap[trans.to], trans.symbol);
    }
    
    // Copy states and transitions from b
    std::map<int, int> bStateMap;
    for (const auto& state : b.getStates()) {
        int newId = nfa.addState(state.isAccepting);
        bStateMap[state.id] = newId;
    }
    
    for (const auto& trans : b.getTransitions()) {
        nfa.addTransition(bStateMap[trans.from], bStateMap[trans.to], trans.symbol);
    }
    
    // Add epsilon transitions
    nfa.addEpsilonTransition(newStart, aStateMap[a.getStartState()]);
    nfa.addEpsilonTransition(newStart, bStateMap[b.getStartState()]);
    
    // Connect accepting states to new end
    for (const auto& state : a.getStates()) {
        if (state.isAccepting) {
            nfa.setAccepting(aStateMap[state.id], false);
            nfa.addEpsilonTransition(aStateMap[state.id], newEnd);
        }
    }
    
    for (const auto& state : b.getStates()) {
        if (state.isAccepting) {
            nfa.setAccepting(bStateMap[state.id], false);
            nfa.addEpsilonTransition(bStateMap[state.id], newEnd);
        }
    }
    
    return nfa;
}

// Create concatenation of two NFAs
NFA RegexCompiler::concatNFA(const NFA& a, const NFA& b) {
    NFA nfa;
    int newStart = nfa.getStartState();
    
    // Copy states from a
    std::map<int, int> aStateMap;
    for (const auto& state : a.getStates()) {
        int newId = nfa.addState(false);
        aStateMap[state.id] = newId;
    }
    
    for (const auto& trans : a.getTransitions()) {
        nfa.addTransition(aStateMap[trans.from], aStateMap[trans.to], trans.symbol);
    }
    
    // Copy states from b
    std::map<int, int> bStateMap;
    for (const auto& state : b.getStates()) {
        int newId = nfa.addState(state.isAccepting);
        bStateMap[state.id] = newId;
    }
    
    for (const auto& trans : b.getTransitions()) {
        nfa.addTransition(bStateMap[trans.from], bStateMap[trans.to], trans.symbol);
    }
    
    // Connect
    nfa.addEpsilonTransition(newStart, aStateMap[a.getStartState()]);
    
    for (const auto& state : a.getStates()) {
        if (state.isAccepting) {
            nfa.addEpsilonTransition(aStateMap[state.id], bStateMap[b.getStartState()]);
        }
    }
    
    return nfa;
}

// Create Kleene star of an NFA
NFA RegexCompiler::kleeneStarNFA(const NFA& a) {
    NFA nfa;
    int newStart = nfa.getStartState();
    int newEnd = nfa.addState(true);
    
    // Copy states from a
    std::map<int, int> stateMap;
    for (const auto& state : a.getStates()) {
        int newId = nfa.addState(false);
        stateMap[state.id] = newId;
    }
    
    for (const auto& trans : a.getTransitions()) {
        nfa.addTransition(stateMap[trans.from], stateMap[trans.to], trans.symbol);
    }
    
    // Add epsilon transitions
    nfa.addEpsilonTransition(newStart, stateMap[a.getStartState()]);
    nfa.addEpsilonTransition(newStart, newEnd);
    
    for (const auto& state : a.getStates()) {
        if (state.isAccepting) {
            nfa.addEpsilonTransition(stateMap[state.id], newEnd);
            nfa.addEpsilonTransition(stateMap[state.id], stateMap[a.getStartState()]);
        }
    }
    
    return nfa;
}

// Create plus (one or more) of an NFA
NFA RegexCompiler::plusNFA(const NFA& a) {
    NFA star = kleeneStarNFA(a);
    NFA concat = concatNFA(a, star);
    return concat;
}

// Create question (zero or one) of an NFA
NFA RegexCompiler::questionNFA(const NFA& a) {
    NFA nfa;
    int newStart = nfa.getStartState();
    int newEnd = nfa.addState(true);
    
    // Copy states from a
    std::map<int, int> stateMap;
    for (const auto& state : a.getStates()) {
        int newId = nfa.addState(false);
        stateMap[state.id] = newId;
    }
    
    for (const auto& trans : a.getTransitions()) {
        nfa.addTransition(stateMap[trans.from], stateMap[trans.to], trans.symbol);
    }
    
    // Add epsilon transitions: can skip (empty) or go through a
    nfa.addEpsilonTransition(newStart, newEnd);  // Skip option
    nfa.addEpsilonTransition(newStart, stateMap[a.getStartState()]);  // Go through a
    
    for (const auto& state : a.getStates()) {
        if (state.isAccepting) {
            nfa.addEpsilonTransition(stateMap[state.id], newEnd);
        }
    }
    
    return nfa;
}


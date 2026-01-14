#include "../include/NFAToDFA.h"
#include <set>
#include <map>
#include <queue>

DFA NFAToDFA::convert(const NFA& nfa) {
    DFA dfa;
    std::map<std::set<int>, int> stateMap;
    std::queue<std::set<int>> workQueue;
    
    // Get alphabet
    std::set<char> alphabet = getAlphabet(nfa);
    
    // Initial state - use DFA's existing start state (state 0)
    std::set<int> initial = nfa.epsilonClosureSingle(nfa.getStartState());
    int initialId = dfa.getStartState();  // Use existing start state instead of creating new one
    stateMap[initial] = initialId;
    workQueue.push(initial);
    
    // Check if initial state is accepting
    for (int state : initial) {
        if (nfa.isAccepting(state)) {
            dfa.setAccepting(initialId, true);
            break;
        }
    }
    
    // Subset construction
    while (!workQueue.empty()) {
        std::set<int> currentNFAStates = workQueue.front();
        workQueue.pop();
        int currentDFAState = stateMap[currentNFAStates];
        
        for (char symbol : alphabet) {
            std::set<int> nextNFAStates = nfa.move(currentNFAStates, symbol);
            nextNFAStates = nfa.epsilonClosure(nextNFAStates);
            
            if (nextNFAStates.empty()) continue;
            
            int nextDFAState;
            if (stateMap.find(nextNFAStates) == stateMap.end()) {
                // New DFA state
                nextDFAState = dfa.addState(false);
                stateMap[nextNFAStates] = nextDFAState;
                workQueue.push(nextNFAStates);
                
                // Check if accepting
                for (int state : nextNFAStates) {
                    if (nfa.isAccepting(state)) {
                        dfa.setAccepting(nextDFAState, true);
                        break;
                    }
                }
            } else {
                nextDFAState = stateMap[nextNFAStates];
            }
            
            dfa.addTransition(currentDFAState, nextDFAState, symbol);
        }
    }
    
    return dfa;
}

std::set<char> NFAToDFA::getAlphabet(const NFA& nfa) {
    std::set<char> alphabet;
    for (const auto& trans : nfa.getTransitions()) {
        if (trans.symbol != '\0') {
            alphabet.insert(trans.symbol);
        }
    }
    return alphabet;
}


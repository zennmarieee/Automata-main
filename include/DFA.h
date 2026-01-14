#ifndef DFA_H
#define DFA_H

#include "NFA.h"
#include <map>
#include <set>
#include <string>

class DFA {
public:
    struct State {
        int id;
        bool isAccepting;
        std::map<char, int> transitions;
        
        State(int id, bool accepting = false) : id(id), isAccepting(accepting) {}
    };
    
    DFA();
    ~DFA();
    
    // State management
    int addState(bool accepting = false);
    void setAccepting(int stateId, bool accepting);
    bool isAccepting(int stateId) const;
    
    // Transition management
    void addTransition(int from, int to, char symbol);
    int getTransition(int from, char symbol) const;
    
    // DFA operations
    bool matches(const std::string& input) const;
    
    // Visualization
    void print() const;
    std::string getGraphviz() const;
    
    // Getters
    int getStartState() const { return startState; }
    const std::vector<State>& getStates() const { return states; }
    
private:
    std::vector<State> states;
    int startState;
};

#endif // DFA_H


#ifndef PUSHDOWN_AUTOMATON_H
#define PUSHDOWN_AUTOMATON_H

#include <string>
#include <vector>
#include <stack>
#include <map>
#include <set>

class PushdownAutomaton {
public:
    struct Transition {
        int fromState;
        char inputSymbol;
        char stackTop;
        int toState;
        std::string stackPush;  // What to push onto stack
        
        Transition(int from, char input, char top, int to, const std::string& push)
            : fromState(from), inputSymbol(input), stackTop(top), 
              toState(to), stackPush(push) {}
    };
    
    PushdownAutomaton();
    ~PushdownAutomaton();
    
    // State management
    int addState(bool accepting = false);
    void setAccepting(int stateId, bool accepting);
    bool isAccepting(int stateId) const;
    
    // Transition management
    void addTransition(int from, char input, char stackTop, int to, const std::string& stackPush);
    
    // PDA operations
    bool accepts(const std::string& input) const;
    
    // Visualization
    void print() const;
    std::string getGraphviz() const;
    
    // Getters
    int getStartState() const { return startState; }
    char getStartStackSymbol() const { return startStackSymbol; }
    const std::vector<Transition>& getAllTransitions() const { return transitions; }
    
private:
    struct Configuration {
        int state;
        std::string input;
        std::string stack;
        std::string path;  // For debugging
        
        bool operator<(const Configuration& other) const {
            if (state != other.state) return state < other.state;
            if (input != other.input) return input < other.input;
            return stack < other.stack;
        }
    };
    
    std::vector<bool> states;  // true if accepting
    std::vector<Transition> transitions;
    int startState;
    char startStackSymbol;
    
    bool acceptsRecursive(const Configuration& config, std::set<Configuration>& visited) const;
    std::vector<Transition> getTransitions(int state, char input, char stackTop) const;
};

#endif // PUSHDOWN_AUTOMATON_H


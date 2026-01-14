#ifndef NFA_H
#define NFA_H

#include <vector>
#include <set>
#include <map>
#include <string>

class NFA {
public:
    struct State {
        int id;
        bool isAccepting;
        
        State(int id, bool accepting = false) : id(id), isAccepting(accepting) {}
    };
    
    struct Transition {
        int from;
        int to;
        char symbol;  // '\0' for epsilon transition
        
        Transition(int from, int to, char symbol = '\0') 
            : from(from), to(to), symbol(symbol) {}
    };
    
    NFA();
    ~NFA();
    
    // State management
    int addState(bool accepting = false);
    void setAccepting(int stateId, bool accepting);
    bool isAccepting(int stateId) const;
    
    // Transition management
    void addTransition(int from, int to, char symbol = '\0');
    void addEpsilonTransition(int from, int to);
    
    // NFA operations
    std::set<int> epsilonClosure(const std::set<int>& states) const;
    std::set<int> epsilonClosureSingle(int state) const;
    std::set<int> move(const std::set<int>& states, char symbol) const;
    bool matches(const std::string& input) const;
    
    // Visualization
    void print() const;
    std::string getGraphviz() const;
    
    // Getters
    int getStartState() const { return startState; }
    const std::vector<State>& getStates() const { return states; }
    const std::vector<Transition>& getTransitions() const { return transitions; }
    
private:
    std::vector<State> states;
    std::vector<Transition> transitions;
    int startState;
    std::map<int, std::vector<Transition>> transitionMap;
    
    void buildTransitionMap();
};

#endif // NFA_H


#ifndef NFA_TO_DFA_H
#define NFA_TO_DFA_H

#include "NFA.h"
#include "DFA.h"

class NFAToDFA {
public:
    static DFA convert(const NFA& nfa);
    
private:
    struct DFAState {
        std::set<int> nfaStates;
        int dfaId;
        
        bool operator<(const DFAState& other) const {
            return nfaStates < other.nfaStates;
        }
    };
    
    static std::set<char> getAlphabet(const NFA& nfa);
};

#endif // NFA_TO_DFA_H


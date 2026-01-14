#ifndef PDA_EXAMPLES_H
#define PDA_EXAMPLES_H

#include "PushdownAutomaton.h"

class PDAExamples {
public:
    // Balanced parentheses (a^n b^n)
    static PushdownAutomaton createBalancedParentheses();
    
    // Palindrome (context-free, not regular)
    static PushdownAutomaton createPalindrome();
    
    // RNA secondary structure (simplified - matching base pairs)
    static PushdownAutomaton createRNASecondaryStructure();
    
    // XML-like bracket matching
    static PushdownAutomaton createXMLBracketMatching();
};

#endif // PDA_EXAMPLES_H


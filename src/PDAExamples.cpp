#include "../include/PDAExamples.h"

PushdownAutomaton PDAExamples::createBalancedParentheses() {
    PushdownAutomaton pda;
    
    // States: q0 (start), q1 (accepting)
    int q0 = pda.getStartState();
    int q1 = pda.addState(true);
    
    // Push 'A' for each 'a', pop 'A' for each 'b'
    // (q0, a, Z) -> (q0, AZ)
    pda.addTransition(q0, 'a', 'Z', q0, "AZ");
    // (q0, a, A) -> (q0, AA)
    pda.addTransition(q0, 'a', 'A', q0, "AA");
    // (q0, b, A) -> (q1, ε)
    pda.addTransition(q0, 'b', 'A', q1, "");
    // (q1, b, A) -> (q1, ε)
    pda.addTransition(q1, 'b', 'A', q1, "");
    // (q1, ε, Z) -> (q1, ε) - accept with empty stack
    pda.addTransition(q1, '\0', 'Z', q1, "");
    
    return pda;
}

PushdownAutomaton PDAExamples::createPalindrome() {
    PushdownAutomaton pda;
    
    // States: q0 (reading first half), q1 (reading second half, accepting)
    int q0 = pda.getStartState();
    int q1 = pda.addState(true);
    
    // Push symbols for first half
    // (q0, a, Z) -> (q0, aZ)
    pda.addTransition(q0, 'a', 'Z', q0, "aZ");
    pda.addTransition(q0, 'b', 'Z', q0, "bZ");
    pda.addTransition(q0, 'a', 'a', q0, "aa");
    pda.addTransition(q0, 'a', 'b', q0, "ab");
    pda.addTransition(q0, 'b', 'a', q0, "ba");
    pda.addTransition(q0, 'b', 'b', q0, "bb");
    
    // Guess middle (odd length palindrome)
    pda.addTransition(q0, 'a', 'a', q1, "");
    pda.addTransition(q0, 'b', 'b', q1, "");
    
    // Match second half
    pda.addTransition(q1, 'a', 'a', q1, "");
    pda.addTransition(q1, 'b', 'b', q1, "");
    
    // Accept with empty stack
    pda.addTransition(q1, '\0', 'Z', q1, "");
    
    return pda;
}


// RNA Secondary Structure PDA
PushdownAutomaton PDAExamples::createRNASecondaryStructure() {
    PushdownAutomaton pda;
    
    // Simplified RNA: A-U, G-C base pairs
    // States: q0 (start), q1 (accepting)
    int q0 = pda.getStartState();
    int q1 = pda.addState(true);
    
    // Push for opening bases
    pda.addTransition(q0, 'A', 'Z', q0, "AZ");
    pda.addTransition(q0, 'G', 'Z', q0, "GZ");
    pda.addTransition(q0, 'A', 'A', q0, "AA");
    pda.addTransition(q0, 'A', 'G', q0, "AG");
    pda.addTransition(q0, 'G', 'A', q0, "GA");
    pda.addTransition(q0, 'G', 'G', q0, "GG");
    
    // Match base pairs: A-U, G-C
    pda.addTransition(q0, 'U', 'A', q1, "");
    pda.addTransition(q0, 'C', 'G', q1, "");
    pda.addTransition(q1, 'U', 'A', q1, "");
    pda.addTransition(q1, 'C', 'G', q1, "");
    
    // Accept with empty stack
    pda.addTransition(q1, '\0', 'Z', q1, "");
    
    return pda;
}


PushdownAutomaton PDAExamples::createXMLBracketMatching() {
    PushdownAutomaton pda;
    
    // States: q0 (start), q1 (accepting)
    int q0 = pda.getStartState();
    int q1 = pda.addState(true);
    
    // Push '<' for opening tags
    pda.addTransition(q0, '<', 'Z', q0, "<Z");
    pda.addTransition(q0, '<', '<', q0, "<<");
    
    // Pop '<' for closing tags
    pda.addTransition(q0, '>', '<', q1, "");
    pda.addTransition(q1, '>', '<', q1, "");
    
    // Accept with empty stack
    pda.addTransition(q1, '\0', 'Z', q1, "");
    
    return pda;
}


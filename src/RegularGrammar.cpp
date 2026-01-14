#include "../include/RegularGrammar.h"
#include <iostream>
#include <algorithm>
#include <map>

// Constructor
RegularGrammar::RegularGrammar() : startSymbol('S') {
    nonterminals.insert('S');
}

// Add a production rule
void RegularGrammar::addProduction(char nonterminal, const std::string& rhs) {
    productions.emplace_back(nonterminal, rhs);
    nonterminals.insert(nonterminal);
    
    for (char c : rhs) {
        if (std::isalnum(c) || c == ' ') {
            // Check if it's a terminal (lowercase, digit, space) or nonterminal (uppercase)
            if (std::isupper(c)) {
                nonterminals.insert(c);
            } else {
                terminals.insert(c);
            }
        }
    }
}

// Generate regular grammar from a given DFA
void RegularGrammar::generateFromDFA(const DFA& dfa) {
    productions.clear();
    nonterminals.clear();
    terminals.clear();
    
    startSymbol = 'S';
    nonterminals.insert('S');
    
    // Handle empty DFA
    if (dfa.getStates().empty()) {
        // Empty language - no productions (or just S -> nothing)
        return;
    }
    
    // Map DFA states to nonterminals
    std::map<int, char> stateToNonterminal;
    char currentNonterminal = 'A';
    
    // First pass: map all states to nonterminals
    for (const auto& state : dfa.getStates()) {
        if (state.id == dfa.getStartState()) {
            stateToNonterminal[state.id] = 'S';
        } else {
            stateToNonterminal[state.id] = currentNonterminal++;
            nonterminals.insert(stateToNonterminal[state.id]);
        }
    }
    
    // Second pass: generate productions from transitions
    for (const auto& state : dfa.getStates()) {
        char fromNT = stateToNonterminal[state.id];
        
        // Generate productions from transitions
        for (const auto& trans : state.transitions) {
            char symbol = trans.first;
            int toState = trans.second;
            
            // Validate toState exists in our mapping
            if (stateToNonterminal.find(toState) == stateToNonterminal.end()) {
                continue;  // Skip invalid transition
            }
            
            char toNT = stateToNonterminal[toState];
            
            // Regular grammar production: fromNT -> symbol toNT
            // This means: read symbol, then continue with toNT
            std::string rhs;
            rhs += symbol;
            rhs += toNT;
            addProduction(fromNT, rhs);
            
            // If target state is accepting, we can also terminate after reading symbol
            // Production: fromNT -> symbol (terminal only, no nonterminal)
            if (dfa.isAccepting(toState)) {
                addProduction(fromNT, std::string(1, symbol));
            }
        }
        
        // If this state is accepting, we can terminate here (epsilon production)
        if (state.isAccepting) {
            // Check if we already have an epsilon production for this nonterminal
            bool hasEpsilon = false;
            for (const auto& prod : productions) {
                if (prod.nonterminal == fromNT && (prod.rhs.empty() || prod.rhs == "ε")) {
                    hasEpsilon = true;
                    break;
                }
            }
            if (!hasEpsilon) {
                addProduction(fromNT, "");  // Epsilon production
            }
        }
    }
}

// Print the regular grammar
void RegularGrammar::print() const {
    std::cout << "Regular Grammar:\n";
    std::cout << "Start Symbol: " << startSymbol << "\n\n";
    
    std::map<char, std::vector<std::string>> grouped;
    for (const auto& prod : productions) {
        grouped[prod.nonterminal].push_back(prod.rhs.empty() ? "ε" : prod.rhs);
    }
    
    for (const auto& group : grouped) {
        std::cout << "  " << group.first << " -> ";
        for (size_t i = 0; i < group.second.size(); ++i) {
            std::cout << group.second[i];
            if (i < group.second.size() - 1) std::cout << " | ";
        }
        std::cout << "\n";
    }
}

// Generate strings from the regular grammar
std::vector<std::string> RegularGrammar::generateStrings(int maxLength, int maxCount) const {
    std::vector<std::string> results;
    int count = 0;
    generateStringsRecursive(startSymbol, "", maxLength, results, count, maxCount);
    return results;
}

void RegularGrammar::generateStringsRecursive(char symbol, std::string current,
                                               int maxLength, std::vector<std::string>& results,
                                               int& count, int maxCount) const {
    // Base case: reached limit
    if (count >= maxCount) return;
    
    // Base case: current string too long
    if (current.length() > maxLength) return;
    
    // Find all productions for this symbol
    std::vector<Production> relevant;
    for (const auto& prod : productions) {
        if (prod.nonterminal == symbol) {
            relevant.push_back(prod);
        }
    }
    
    // If no productions found, this is a dead end
    if (relevant.empty()) {
        return;
    }
    
    // Process each production
    for (const auto& prod : relevant) {
        if (count >= maxCount) return;
        
        // Handle epsilon production (empty or "ε")
        if (prod.rhs.empty() || prod.rhs == "ε") {
            // Epsilon production means we can terminate here with current string
            // Check if we should add it (avoid duplicates)
            bool isDuplicate = false;
            for (const auto& s : results) {
                if (s == current) {
                    isDuplicate = true;
                    break;
                }
            }
            if (!isDuplicate && current.length() <= maxLength) {
                results.push_back(current);
                count++;
            }
            continue;  // Move to next production
        }
        
        // Process non-epsilon production
        // In a regular grammar, RHS is: (terminals)* (nonterminal)?
        std::string newCurrent = current;
        size_t i = 0;
        bool foundNonterminal = false;
        char nonterminal = '\0';
        
        // Process characters left to right
        while (i < prod.rhs.length()) {
            char c = prod.rhs[i];
            
            if (std::isupper(c)) {
                // Found nonterminal - this must be the last character (regular grammar property)
                foundNonterminal = true;
                nonterminal = c;
                break;  // Stop processing, nonterminal is at the end
            } else if (std::islower(c) || std::isdigit(c) || c == ' ') {
                // Terminal character - add to current string
                newCurrent += c;
                i++;
                
                // Check if we've exceeded max length
                if (newCurrent.length() > maxLength) {
                    break;  // Skip this production
                }
            } else {
                // Unknown character type, skip it
                i++;
            }
        }
        
        // If we exceeded max length, skip this production
        if (newCurrent.length() > maxLength) {
            continue;
        }
        
        // Now handle based on whether we found a nonterminal
        if (foundNonterminal) {
            // We have: terminals + nonterminal
            // Recursively expand the nonterminal with the new current string
            generateStringsRecursive(nonterminal, newCurrent, maxLength, results, count, maxCount);
        } else {
            // We have: only terminals (no nonterminal)
            // This is a complete string - add it if valid and not duplicate
            if (newCurrent.length() <= maxLength) {
                bool isDuplicate = false;
                for (const auto& s : results) {
                    if (s == newCurrent) {
                        isDuplicate = true;
                        break;
                    }
                }
                if (!isDuplicate) {
                    results.push_back(newCurrent);
                    count++;
                }
            }
        }
    }
}


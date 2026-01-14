#include "../include/ApproximateMatching.h"
#include <algorithm>
#include <climits>
#include <vector>

NFA ApproximateMatching::createApproximateNFA(const std::string& pattern, int maxErrors) {
    NFA nfa;
    
    // Handle empty pattern
    if (pattern.empty()) {
        nfa.setAccepting(nfa.getStartState(), true);
        return nfa;
    }
    
    // Create states: (position, errors)
    // Note: NFA already has a start state (state 0), so our states start from 1
    // State structure: actualStateId = 1 + position * (maxErrors + 1) + errors
    int patternLen = pattern.length();
    int statesPerPosition = maxErrors + 1;
    
    // Create all states (excluding the NFA's start state which is already state 0)
    std::vector<int> stateIds;
    for (int pos = 0; pos <= patternLen; ++pos) {
        for (int err = 0; err <= maxErrors; ++err) {
            bool accepting = (pos == patternLen);
            int actualStateId = nfa.addState(accepting);
            stateIds.push_back(actualStateId);
        }
    }
    
    // Helper function to get state ID
    auto getStateId = [&](int pos, int err) -> int {
        if (pos < 0 || pos > patternLen || err < 0 || err > maxErrors) return -1;
        int index = pos * statesPerPosition + err;
        return (index < stateIds.size()) ? stateIds[index] : -1;
    };
    
    // Add transitions
    for (int pos = 0; pos < patternLen; ++pos) {
        for (int err = 0; err <= maxErrors; ++err) {
            int currentState = getStateId(pos, err);
            if (currentState == -1) continue;
            char expectedChar = pattern[pos];
            
            // Match (no error)
            if (err <= maxErrors) {
                int nextState = getStateId(pos + 1, err);
                if (nextState != -1) {
                    nfa.addTransition(currentState, nextState, expectedChar);
                }
            }
            
            // Substitution (1 error)
            if (err < maxErrors) {
                int nextState = getStateId(pos + 1, err + 1);
                if (nextState != -1) {
                    // DNA alphabet only: A, T, G, C (uppercase)
                    const char dna[4] = {'A','T','G','C'};
                    for (char c : dna) {
                        if (c != expectedChar) {
                            nfa.addTransition(currentState, nextState, c);
                        }
                    }
                }
            }
            
            // Insertion (1 error, stay at same position)
            if (err < maxErrors) {
                int nextState = getStateId(pos, err + 1);
                if (nextState != -1) {
                    const char dna[4] = {'A','T','G','C'};
                    for (char c : dna) {
                        nfa.addTransition(currentState, nextState, c);
                    }
                }
            }
            
            // Deletion (1 error, skip character)
            if (err < maxErrors) {
                int nextState = getStateId(pos + 1, err + 1);
                if (nextState != -1) {
                    nfa.addEpsilonTransition(currentState, nextState);
                }
            }
        }
    }
    
    // Start from state (0, 0) - the first state we created
    int startStateId = getStateId(0, 0);
    if (startStateId != -1) {
        nfa.addEpsilonTransition(nfa.getStartState(), startStateId);
    }
    
    return nfa;
}

std::vector<std::pair<int, int>> ApproximateMatching::findMatches(
    const std::string& text,
    const std::string& pattern,
    int maxErrors) {
    
    std::vector<std::pair<int, int>> matches;
    
    // Handle empty pattern
    if (pattern.empty()) {
        // Empty pattern matches everywhere
        for (size_t i = 0; i <= text.length(); ++i) {
            matches.push_back({i, i - 1});  // Empty match at each position
        }
        return matches;
    }
    
    // Use sliding window approach
    for (size_t i = 0; i < text.length(); ++i) {
        for (size_t len = 1; len <= pattern.length() + maxErrors && i + len <= text.length(); ++len) {
            std::string substring = text.substr(i, len);
            int distance = levenshteinDistance(pattern, substring);
            
            if (distance <= maxErrors) {
                matches.push_back({i, i + len - 1});
            }
        }
    }
    
    return matches;
}

std::vector<std::pair<int, int>> ApproximateMatching::findBiologicalMatches(
    const std::string& sequence,
    const std::string& pattern,
    int maxErrors) {
    
    // For biological sequences (DNA/RNA), we only use A, T, G, C (or U for RNA)
    std::vector<std::pair<int, int>> matches;
    
    // Handle empty pattern
    if (pattern.empty()) {
        for (size_t i = 0; i <= sequence.length(); ++i) {
            matches.push_back({i, i - 1});
        }
        return matches;
    }
    
    NFA approxNFA = createApproximateNFA(pattern, maxErrors);
    
    // Sliding window
    for (size_t start = 0; start < sequence.length(); ++start) {
        size_t minLen = (maxErrors >= pattern.length()) ? 1 : (pattern.length() - maxErrors);
        for (size_t len = minLen; 
             len <= pattern.length() + maxErrors && start + len <= sequence.length(); 
             ++len) {
            std::string window = sequence.substr(start, len);
            if (approxNFA.matches(window)) {
                matches.push_back({start, start + len - 1});
            }
        }
    }
    
    return matches;
}

int ApproximateMatching::levenshteinDistance(const std::string& s1, const std::string& s2) {
    int m = s1.length();
    int n = s2.length();
    
    std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1));
    
    for (int i = 0; i <= m; ++i) dp[i][0] = i;
    for (int j = 0; j <= n; ++j) dp[0][j] = j;
    
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (s1[i-1] == s2[j-1]) {
                dp[i][j] = dp[i-1][j-1];
            } else {
                dp[i][j] = 1 + std::min({dp[i-1][j], dp[i][j-1], dp[i-1][j-1]});
            }
        }
    }
    
    return dp[m][n];
}


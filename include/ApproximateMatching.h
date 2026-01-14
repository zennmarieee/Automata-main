#ifndef APPROXIMATE_MATCHING_H
#define APPROXIMATE_MATCHING_H

#include "NFA.h"
#include <string>
#include <vector>

class ApproximateMatching {
public:
    // Levenshtein distance-based approximate matching using NFA
    static NFA createApproximateNFA(const std::string& pattern, int maxErrors);
    
    // Find all approximate matches in a text
    static std::vector<std::pair<int, int>> findMatches(
        const std::string& text, 
        const std::string& pattern, 
        int maxErrors);
    
    // Biological sequence matching (DNA/RNA)
    static std::vector<std::pair<int, int>> findBiologicalMatches(
        const std::string& sequence,
        const std::string& pattern,
        int maxErrors);
    
private:
    static int levenshteinDistance(const std::string& s1, const std::string& s2);
};

#endif // APPROXIMATE_MATCHING_H


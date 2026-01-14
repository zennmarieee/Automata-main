# Regex → NFA → DFA Search System: Process Description

## Overview
This document explains the process and architecture of our system, which implements pattern matching using regular expressions (regex) by converting them into Non-deterministic Finite Automata (NFA) and then into Deterministic Finite Automata (DFA). The DFA is used for efficient text searching.

## System Workflow

1. **Regex Input**
   - The user provides a regular expression as a search query.

2. **Regex to NFA Compilation**
   - The system parses the regex and converts it into postfix notation.
   - Using standard automata theory constructions (concatenation, union, star, etc.), the regex is compiled into an NFA.
   - This is handled by the `RegexCompiler` module.

3. **NFA to DFA Conversion**
   - The NFA is converted into a DFA using the subset construction algorithm.
   - This step is managed by the `NFAToDFA` module.

4. **DFA Matching**
   - The DFA processes the input text, transitioning between states for each character.
   - If the DFA reaches an accepting state, a match is found.
   - This allows for fast and reliable pattern matching.

## Component Interaction
- **RegexCompiler**: Parses and compiles regex to NFA.
- **NFAToDFA**: Converts NFA to DFA.
- **DFA Matcher**: Uses DFA to search text for matches.

## Algorithms Used
- **Regex Parsing**: Converts infix regex to postfix for easier processing.
- **NFA Construction**: Builds NFA using Thompson's construction.
- **Subset Construction**: Converts NFA to DFA.
- **DFA Matching**: Linear scan of text using DFA transitions.

## Example
1. Input regex: `a(b|c)*d`
2. RegexCompiler builds NFA for this pattern.
3. NFAToDFA converts the NFA to a DFA.
4. DFA matcher scans text and finds matches for the pattern.

## Diagram
```
Regex Query
    ↓
RegexCompiler (Regex → NFA)
    ↓
NFAToDFA (NFA → DFA)
    ↓
DFA Matcher (Search Text)
```

## Design Choices
- Using DFA for matching improves speed compared to NFA.
- Modular design allows easy extension and testing.

## Conclusion
This system efficiently implements regex-based search by leveraging automata theory, making it suitable for fast and flexible pattern matching in text.


# Automata Tools for Pattern Matching and Bioinformatics

A modular C++17 program for exploring automata theory and its applications in pattern matching and bioinformatics. The system demonstrates how regular and context-free languages can be used for text and sequence analysis, with interactive modules and visualizations.


## Features

### 1. Regex Pattern Matching (Regex → NFA → DFA)
- Enter a regular expression to build an NFA and DFA for efficient pattern matching.
- Supports standard regex operators: concatenation, union (|), star (*), plus (+), question mark (?), and grouping.
- Test input strings and view automata visualizations.

### 2. Language Generation (Regular Grammar)
- Generate a regular grammar from a regex-derived DFA.
- Produce example strings from the grammar to illustrate the language.
- View grammar rules and their structure.

### 3. Biological Sequence Approximate Matching (DNA)
- Search for DNA patterns in sequences, allowing for mismatches (insertions, deletions, substitutions).
- Specify the maximum allowed errors (edit distance).
- See all matching positions and intervals in the sequence.

### 4. RNA Structural Validation (Pushdown Automata)
- Validate RNA secondary structures using a predefined context-free grammar and PDA.
- Input RNA sequences (A, U, C, G) and check for valid base pairing and nesting.
- Visualize the PDA and its transitions.

### 5. Visualization
- Visualize NFAs, DFAs, PDAs, and regular grammars as diagrams.
- Export automata and grammar structures (e.g., Graphviz DOT files).

## Building

### Using CMake (Recommended)

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### Manual Compilation

```bash
g++ -std=c++17 -I./include src/*.cpp main.cpp -o FormalLanguagesAutomata
```

On Windows with MSVC:
```cmd
cl /EHsc /std:c++17 /I./include src\*.cpp main.cpp /Fe:FormalLanguagesAutomata.exe
```

## Running

```bash
./FormalLanguagesAutomata
```

Or on Windows:
```cmd
FormalLanguagesAutomata.exe
```

The program provides an interactive menu to explore different demonstrations.

## Project Structure

```
.
├── include/              # Header files
│   ├── NFA.h
│   ├── DFA.h
│   ├── RegexCompiler.h
│   ├── NFAToDFA.h
│   ├── RegularGrammar.h
│   ├── ApproximateMatching.h
│   ├── PushdownAutomaton.h
│   └── PDAExamples.h
├── src/                  # Implementation files
│   ├── NFA.cpp
│   ├── DFA.cpp
│   ├── RegexCompiler.cpp
│   ├── NFAToDFA.cpp
│   ├── RegularGrammar.cpp
│   ├── ApproximateMatching.cpp
│   ├── PushdownAutomaton.cpp
│   └── PDAExamples.cpp
├── main.cpp              # Main demo program
├── CMakeLists.txt        # CMake build configuration
└── README.md             # This file
```


## Example Usage

### Regex Pattern Matching
- Pattern: `(a|b)c*` matches strings like `a`, `b`, `ac`, `bc`, `acc`, etc.
- Input: `accc` → Output: Match found

### Regular Grammar Generation
- Regex: `(a|b)c*` → Example strings: `a`, `b`, `ac`, `bc`, `acc`, etc.

### Approximate DNA Matching
- Sequence: `ATGCCG`, Pattern: `ATGC`, Max errors: 1
- Output: Matches at positions (0,3), (1,4), etc.

### RNA Structure Validation
- Input: `AUGC` → Output: Accepted (valid RNA structure)

## Examples




## Theory

This project demonstrates:

1. **Regular Languages:**
   - Recognized by finite automata (NFA/DFA)
   - Used for pattern matching and language generation
   - Expressed as regular expressions or regular grammars

2. **Context-Free Languages:**
   - Recognized by pushdown automata (PDA)
   - Required for nested and recursive structures (e.g., RNA pairing)

3. **Approximate Matching:**
   - Extends automata to handle errors (edit distance)
   - Essential for biological sequence analysis (DNA/RNA)


## Requirements

- C++17 compatible compiler (GCC, Clang, or MSVC)
- CMake 3.10 or higher (optional, for build system)


## License

This is an educational project demonstrating formal language theory and its applications in pattern matching and bioinformatics.


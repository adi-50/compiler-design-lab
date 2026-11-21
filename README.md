# Compiler Design Lab

Compiler Design lab practicals implemented in C.

## Practicals

1. Lexical Analyzer - Tokenizes input source code into keywords, identifiers, constants, and operators.
2. FIRST and FOLLOW - Computes FIRST and FOLLOW sets for a given grammar.
3. LL(1) Parser - Predictive LL(1) parsing using a stack.
4. Operator Precedence Parser - Shift-reduce parser using an operator precedence table.
5. LR(0) Parser - Bottom-up parsing for parenthesis grammar.
6. SLR(1) Parser - SLR parsing for arithmetic expressions.
7. CLR(1) Parser - Canonical LR(1) parser with lookahead.
8. LALR(1) Parser - LALR(1) parser with merged states.

## How to Compile and Run

Compile each program using gcc:

```bash
# Practical 1
cd 01-lexical-analyzer
gcc lexical_analyzer.c -o lex
./lex

# Practical 2
cd ../02-first-and-follow
gcc first_follow.c -o ff
./ff

# Practical 3
cd ../03-ll1-parser
gcc ll1_parser.c -o ll1
./ll1

# Practical 4
cd ../04-operator-precedence-parser
gcc operator_precedence.c -o opp
./opp

# Practical 5
cd ../05-lr0-parser
gcc lr0_parser.c -o lr0
./lr0

# Practical 6
cd ../06-slr1-parser
gcc slr1_parser.c -o slr1
./slr1

# Practical 7
cd ../07-clr1-parser
gcc clr1_parser.c -o clr1
./clr1

# Practical 8
cd ../08-lalr1-parser
gcc lalr1_parser.c -o lalr1
./lalr1
```

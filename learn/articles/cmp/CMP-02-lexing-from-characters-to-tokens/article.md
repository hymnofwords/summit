## The 60-second version

Lexing (scanning) reads a raw stream of characters, skips comments and whitespace, and emits a flat stream of typed **tokens** carrying source spans.

- **Tokens vs lexemes:** a *token* is the category (`INT_LIT`, `IDENT`, `IF`), while the *lexeme* is the raw slice (`42`, `count`, `if`). Token shapes are **regular languages**—which cannot match arbitrarily nested parentheses ([[CMP-02.01]]).
- **Regex → NFA → DFA → Min-DFA:** **Thompson's construction** builds an $\varepsilon$-NFA in $O(|r|)$, **subset construction** determinises it into a DFA (worst-case $2^{|Q|}$ states), and **Hopcroft's algorithm** minimises it in $O(|Q|\log|Q|)$ ([[CMP-02.02]]).
- **Maximal munch (longest match)** always consumes the longest valid prefix, breaking equal-length ties by rule priority (so keywords beat generic identifiers) ([[CMP-02.03]]).
- **Hand-written lexers** dominate real compilers because languages sneak in context-sensitive quirks: Python `INDENT`/`DEDENT` stacks, nested comments, string interpolation, `>>` in generic types, UTF-8, and C's `typedef` lexer hack ([[CMP-02.04]]).

## Use this when

**`returnValue` gets mis-lexed as `RETURN` followed by `IDENT("Value")`.** Maximal munch is broken—do not match keyword prefixes greedily without reading the full identifier first ([[CMP-02.03]]).

**You need to lex nested `/* /* comment */ */` blocks or balanced braces.** Finite automata have bounded memory—use an explicit nesting counter or stack in the lexer ([[CMP-02.01]], [[CMP-02.04]]).

**A regex engine hangs on a long invalid input.** Backtracking NFAs take exponential time on catastrophic patterns like `(a+)+b`; DFA-based lexing runs strictly in $O(n)$ time ([[CMP-02.02]]).

**You are writing a lexer for a new language.** Write a clean switch-based hand-written lexer with a 1-character peek and span tracker—faster, simpler, and far better error messages than generated tables ([[CMP-02.04]]).

**Not this topic:** grammar rules, precedence and AST building are in [[CMP-03]].

### Where does a word end?

Read the characters total12 followed by a space, a plus sign and 3. Should the first number token be 12 or 3?

In a language that allows digits after the first letter of a name, the lexer keeps reading until the space. It hands the parser one identifier called total12, a plus token and the number 3. Change total12 to total followed by a space and 12. Now the lexer finds two tokens there, even if the parser rejects that sequence.

## When you're stuck on a problem like this

1. **Separate tokenisation from parsing.** Never let the parser skip whitespace or decode escape sequences ([[CMP-02.01]]).
2. **Test tie-breakers explicitly.** Check `if` vs `iff`, `=` vs `==`, `.` vs `..` vs `0.5`, `-` vs `->` vs `--` ([[CMP-02.03]]).
3. **Avoid backing up endlessly.** Save the last *accepting* state and index during maximal munch so invalid suffixes rewind cleanly without quadratic re-scanning ([[CMP-02.03]]).
4. **Watch out for `>>` in nested generics (`List<List<int>>`).** Emit two `>` tokens and let the parser combine them for bitshift if needed ([[CMP-02.04]]).

### Three small cases

**`1..10` in Rust/Ruby fails to lex as `INT(1), DOTDOT, INT(10)`.** After reading `1.`, the lexer sees another `.` instead of a digit—it needs 2-character lookahead (`peekNext()`) or maximal-munch rollback to stop at `1` ([[CMP-02.03]]).

**Python sees a line ending with inconsistent tabs and spaces.** The lexer maintains an indentation stack: dedents must match a prior column exactly or raise `IndentationError` ([[CMP-02.04]]).

**In C, `a * b;` means either multiplication OR declaring pointer `b` of type `a`.** The famous "lexer hack" shares a set of known `typedef` names from the symbol table back into the lexer ([[CMP-02.04]]).

## Cheat card

| Transformation | Algorithm | Time / Size bound |
|---|---|---|
| Regex → $\varepsilon$-NFA | Thompson's construction | $O(\|r\|)$ states & transitions |
| $\varepsilon$-NFA → DFA | Subset (powerset) construction | Worst-case $O(2^{\|Q\|})$ states |
| DFA → Min-DFA | Hopcroft's partition refinement | $O(\|\Sigma\|\cdot\|Q\|\log\|Q\|)$ |
| DFA execution | Table lookup per byte | Strictly $O(n)$ (1 step/char!) |

**Disambiguation rules:** (1) Longest match wins (**maximal munch**). (2) Equal-length tie: first declared rule wins (keywords before identifiers).

**The one sentence.** Lexing turns raw characters into clean, spanned tokens in linear time by combining regular-language recognition with longest-match disambiguation.

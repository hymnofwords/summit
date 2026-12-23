---
id: DP-03.08
title: "Parsing a grammar (CYK)"
level: L4
hard: false
prereqs: [DP-03.05]
cues: ["parse a string with a grammar", "context-free grammar", "cyk algorithm", "chomsky normal form", "rules a -> b c and a -> letter", "which nonterminals produce this substring", "count parse trees", "dp over substrings with rules", "cubic in the length times the number of rules", "recognise a language"]
---

> [!story] The rule book
> A rule book says how to build sentences out of smaller phrases. There are five rules: a sentence `S` is a phrase `A` followed by a phrase `B`, or a phrase `A` followed by a phrase `T`; a phrase `T` is a sentence followed by a `B`; an `A` is the letter `a`; a `B` is the letter `b`. Is the word `aabb` a sentence? Is `aab`?
>
> A person can try the rules and back up when they fail. A table can answer for every piece of the word at once, shortest pieces first.

Parsing is where interval DP meets language theory. The table is again `f[l][r]`, but a cell no longer holds a number: it holds **which grammar symbols can produce the letters** `l..r`, or how many ways each can.

### The picture: bricks and mortar

> [!picture] Building a wall from the bottom up
> Each letter of the word is a single brick. A rule says that two neighbouring blocks of bricks, with the right labels, can be glued into a bigger block with a new label. The bottom row is the letters; each higher row is built from glued pairs; the top block must carry the label `S`.
>
> | In the wall | In the program |
> |---|---|
> | a single brick | a letter `w[i]` with rules `A → letter` |
> | a block of bricks `l..r` | the cell `f[l][r]` |
> | a label on a block | a nonterminal `A` in the cell (or its count) |
> | gluing a left block labelled `B` and a right block labelled `C` | the rule `A → B C` with a split at `k` |
> | the whole wall with label `S` | `f[0][n - 1]` contains `S` |

![A pyramid for the word aabb. The bottom row has the letter blocks A, A, B, B. The row above has no block, S for the letters ab, and no block. The next row has no block and T for the letters abb. The top block is S for the whole word.](img/wall.svg)

### The idea in plain words

**Two kinds of rules.** A grammar in **two-part form** (Chomsky normal form) has only rules `A → B C`, with exactly two symbols on the right, and rules `A → c` with one letter. Any grammar can be rewritten into this form with a few extra symbols; in a contest the grammar is usually given in this form already.

**A cell holds a set of symbols.** `f[l][r]` is the set of symbols `A` that can produce the word `w[l..r]`.

**Single letters.** `A` is in `f[i][i]` if there is a rule `A → w[i]`.

**Longer pieces.** `A` is in `f[l][r]` if some rule `A → B C` and some split `k` have `B` in `f[l][k]` and `C` in `f[k + 1][r]`.

**Counting instead of recognising.** Keep for each symbol the *number* of trees instead of a yes or no. A rule adds `f[l][k][B] · f[k + 1][r][C]` to `f[l][r][A]`. A word is in the language if the count for `S` over the whole word is positive.

### A tiny example by hand

The rules: `S → A B`, `S → A T`, `T → S B`, `A → a`, `B → b`. The word is `aabb`.

> [!pause] Before the table: predict
> The piece `ab` is at positions 1 to 2. Which symbol can produce it? And the piece `abb`?

{{trace: DP-03/cyk.trace.md}}

The piece `ab` is `A` followed by `B`, and the rule `S → A B` makes it an `S`. The piece `abb` is an `S` (the piece `ab`) followed by a `B`, and the rule `T → S B` makes it a `T`. The whole word `aabb` is an `A` (the first letter) followed by a `T` (the piece `abb`), and the rule `S → A T` makes it an `S`. So `aabb` is a sentence.

For the piece `aab` nothing applies, and a check of all 510 words of length 1 to 8 over `a` and `b` shows that only `ab`, `aabb`, `aaabbb` and `aaaabbbb` are sentences: the language is `a`'s followed by the same number of `b`'s.

### The precise version

**CYK, counting version.**
1. For every `i`, for every rule `A → c` with `c = w[i]`: `f[i][i][A] += 1`.
2. For `len = 2, ..., n`, for every `l` with `r = l + len - 1`, for every rule `A → B C`, for every `k` from `l` to `r - 1`:
   `f[l][r][A] += f[l][k][B] · f[k + 1][r][C]` (modulo a prime).
3. The answer is `f[0][n - 1][S]`.

{{code: DP-03/cyk.teach.cpp region=solve}}

Rules to remember:

1. **Two parts per rule.** A rule with three symbols on the right is rewritten: `S → A B C` becomes `S → A T` and `T → B C`.
2. **Shortest pieces first.** The cell `(l, r)` reads shorter pieces `(l, k)` and `(k + 1, r)`.
3. **Splits run from** `l` **to** `r - 1`**.** Both parts must be non-empty.
4. **Yes-or-no versus counts.** For recognising only, use a boolean "or"; for counting, add products and reduce modulo a prime.

### Why it works

**In one breath.** A piece produced by `A → B C` is a left piece produced by `B` and a right piece produced by `C`, so every derivation of a piece is built from derivations of two shorter pieces.

**Proof.** We show `f[l][r][A]` is the number of parse trees with root `A` whose leaves read `w[l..r]`, by induction on the length.

- *Base case.* A tree with one leaf is a single rule `A → c`, so `f[i][i][A]` counts the rules with the letter `w[i]`.
- *Step.* A tree with root `A` and at least two leaves has a root rule of the form `A → B C`, with left subtree reading some `w[l..k]` and right subtree reading `w[k + 1..r]` for exactly one `k`. The two subtrees can be chosen independently, so the number of trees for this rule and this `k` is the product `f[l][k][B] · f[k + 1][r][C]`. Different rules or different `k` give different trees, so the sum over rules and splits counts each tree once. ∎

**Why two-part form matters.** With a rule of three symbols the number of split points to try would be two, and the table would have no natural shape. In two-part form each rule has one split.

**Link to the matrix chain.** For the single rule `S → S S` and `S → a`, the count of trees for `aaaa...` is the number of ways to bracket the word, the Catalan numbers of section 05: 14 for five letters and 42 for six. The program that printed them is below, with the count of cells and splits.

{{code: DP-03/catalan.run.md}}

**Check on the tiny example.** The trace shows `S` in the cell for the whole word with one tree. ✓

### What it costs

`O(n²)` cells, each tried against every rule and every split: `O(n³ · R)` time for `R` rules, with `O(n² · m)` memory for `m` symbols (or the count per symbol). For `n = 500` and 100 rules that is about `2 · 10^9` steps, which is too slow; contest limits are usually `n ≤ 200`. A faster way for recognising only is to keep each cell as a bit set of symbols; then the work per split is a few word operations.

### Example problem E1: counting parse trees

> **Problem.** A grammar has `m` symbols numbered `0..m - 1`, with `0` the start symbol, `b` rules `A → B C` and `t` rules `A → letter`. Count the parse trees of a word of `a` and `b` letters, modulo 998244353.
>
> Limits: `1 ≤ n ≤ 200`, `m ≤ 30`, `b ≤ 100`.
>
> Example: the rules `0 → 0 0` and `0 → a` on the word `aaaaa` give 14. On `aaaaaaaa` they give 429. The rules `0 → 1 1` and `1 → a` give 0 on `ab`.

**Plan.** The counting version of the table.

The program was compared with a brute force that counts trees by plain recursion on the symbol and the substring, with no table. The random inputs have 1 to 3 symbols, 1 to 5 binary rules, 1 to 4 letter rules and a word of 1 to 8 letters. The hand-made inputs include the grammar `0 → 0 0`, `0 → a` on `a` (1), `aaaaa` (14) and `aaaaaaaa` (429); a two-symbol grammar on `ab` (1); a grammar with no matching letter on `ab` (0); a grammar with the same rule twice on `aaa` (8); and a three-symbol grammar on `abab` (2).

**Cost.** `O(n³ · R)` time.

**Contest version.**

{{code: DP-03/cyk.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the wall stops helping
> A wall is built from glued pairs. Some parsing problems need more.
>
> | The picture says | What to remember |
> |---|---|
> | every rule glues exactly two blocks | true only after conversion to two-part form |
> | one parse is enough | an *ambiguous* grammar has several trees for one word, and counting asks for all of them |
> | the table is cubic | specialised parsers for restricted grammars run in linear time, which matters for real programming languages |
> | letters are single characters | in real parsers the pieces are tokens from a scanner |
> | any grammar can be parsed | the grammar must be context-free; rules that depend on the surrounding symbols are a different, harder problem |

### Mistakes and misconceptions

> [!watch] A rule with three symbols
> The table splits a piece in two. A rule `S → A B C` must be rewritten as `S → A T` and `T → B C` first. With the rewritten rules, `abc` is a sentence and `abb` is not.

> [!watch] Counting with "or"
> A boolean cell says whether a word can be produced, not in how many ways. On `aaa` with the rules `0 → 0 0` and `0 → a`, the boolean table says yes and the counting table says 2.

> [!watch] Forgetting the modulus
> The number of trees grows quickly: 1,767,263,190 for 20 letters under the simplest ambiguous rule. Reduce after each product and each sum.

> [!watch] Splitting at the right end
> The split `k` runs up to `r - 1`. With `k = r` the right part is empty.

> [!watch] Filling longer pieces before shorter ones
> A cell reads the cells of both parts, which are shorter. A loop over `l` first and `r` second reads cells that are not yet filled.

> [!watch] Not filling the single letters first
> Pieces of length 1 come from the rules of the kind `A → a`. If you begin with length 2, all shorter cells are empty, no rule ever fits, and every word is rejected. Fill the diagonal first, for each letter and each rule.

> [!watch] Accepting a word because the last cell is not empty
> The cell for the whole word may contain a symbol that is not the start. With `S → A B`, `A → a`, `B → b`, the word `a` gives the symbol `A`, but it is not a sentence. Ask whether the **start symbol** stands in the cell.

### Check yourself

**1. Predict.** With the rules `S → A B`, `A → a`, `B → b`, is `ab` a sentence?

<details class="answer">
<summary>Which rule builds it?</summary>

Yes. `A` produces the first letter, `B` the second, and `S → A B` glues them.

</details>

**2. True or false.** If a word has a parse tree, it has exactly one.

<details class="answer">
<summary>Try aaa under S → S S | a</summary>

False. With the rules `S → S S` and `S → a`, the word `aaa` has two trees: `(a a) a` and `a (a a)`.

</details>

**3. Find the bug.** A program loops `k` from `l` to `r`. What goes wrong?

<details class="answer">
<summary>What is the right part when k = r?</summary>

When `k = r` the right part `k + 1..r` is empty, and the program reads a cell that was never filled or is out of range. The split must stop at `r - 1`.

</details>

**4. What changes if...** a word is only to be recognised, not counted?

<details class="answer">
<summary>What does a cell need to store?</summary>

A yes or no per symbol, so a bit mask. A rule sets the bit for `A` if the bit for `B` is set on the left and the bit for `C` on the right.

</details>

**5. Compute by hand.** With `S → S S` and `S → a`, how many trees does `aaaa` have?

<details class="answer">
<summary>Use the Catalan numbers</summary>

5. It is the number of groupings of four letters, `C(3) = 5`, as in the printed table.

</details>

**6. Explain it back.** In three sentences, say why each rule needs exactly two symbols.

<details class="answer">
<summary>What does the table split?</summary>

The table splits a piece into two parts at one point. A rule with two symbols matches that split exactly. A rule with more symbols would need two or more split points, so such rules are first rewritten into rules with two symbols.

</details>

### Change one thing

Replace the rule `S → A T` by nothing. Predict first: which words are still sentences?

Only `ab`. The rule `S → A B` alone makes a sentence from one `a` and one `b`, so the longer sentences `aabb`, `aaabbb` and the rest disappear. Output of `learn/work/DP-03/demos/v08.py` for the full grammar:

```text
words checked 510 accepted ['ab', 'aabb', 'aaabbb', 'aaaabbbb'] disagreements 0
aaa trees: 2 aaaaa trees: 14
without S -> A T, accepted: ['ab']
```

### Variants and extensions

- **Converting a grammar.** Remove rules that produce nothing, rules `A → B` with one symbol, and rules with three or more symbols; each step adds a few symbols.
- **Best parse.** Give each rule a cost and keep the smallest cost per symbol; this is the same as the sections before it.
- **Printing a tree.** Store for each cell and symbol one rule and split that built it.
- **Bit-set recognising.** Pack the symbols into a word, and the work per split becomes a few operations.
- **Other classes of grammar.** For restricted grammars the parser can be linear.

### What to practise next

- Write the rules for balanced brackets in two-part form and run `(())` by hand.
- Add `S → S S` to the example grammar and count the trees for `abab`.
- Revisit sections 01 to 08 and, for each, write down: what is the stretch, what is the split, and what does the cell hold?

### Quick recap

- Parsing a word with rules `A → B C` and `A → letter` is an interval table where a cell holds symbols or counts.
- A cell `(l, r)` combines two shorter cells at a split `k` through a rule.
- Rules must have two symbols on the right; longer rules are rewritten first.
- `O(n³ · R)` time; use bit sets to recognise faster.
- Counting trees with `S → S S` gives the Catalan numbers, the same as matrix-chain groupings.

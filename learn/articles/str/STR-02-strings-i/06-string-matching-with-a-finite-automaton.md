---
id: STR-02.06
title: "String matching with a finite automaton"
level: L4
hard: false
prereqs: [STR-02.05]
cues: ["automaton", "DP over matched prefix", "avoid a forbidden word", "stream of characters", "undo a typed letter"]
---

> [!story]
> You must count the passwords of length 20 that never contain the word `abab`. Building every password is out of the question: with three letters there are 3²⁰, about 3.5 billion. A program that writes one letter at a time needs to know, after each letter, how close it is to spelling the word.

What must it remember? Not the whole password. Only how many letters of `abab` are currently at the end of it.

### The picture

> [!picture] A turnstile guard with a small card
> A guard at a turnstile watches people pass one by one. The guard cannot remember the whole crowd, only one card showing a number. Each person makes the guard swap the card for another, following a fixed table. When the card shows the final number, the secret sequence has just walked through.
>
> | At the turnstile | In the automaton |
> |---|---|
> | the card | the state: letters of the pattern matched |
> | one person walking through | one text character |
> | the fixed table | the transition table |
> | the final card | a match ends here |

Fill in a row by hand before you trust the program.

### Where the picture breaks

A guard might lose the card or make a mistake. The table is total and exact: every state has one answer for every letter, and the answer depends on nothing else.

### The idea in plain words

A **finite automaton** is a machine with a small, fixed set of **states**. It reads one symbol at a time and moves to another state by a fixed table. For matching, the state is the length of the longest beginning of the pattern that ends the text read so far. All history that can matter is inside that number.

### A tiny example by hand

The pattern is `abab`. There are five states, 0 to 4.

{{trace: STR-02/06.trace.md}}

Read state 3. You hold `aba`. Reading `b` completes `abab`, state 4. Reading `a` gives `abaa`. The longest beginning of the pattern at its end is just `a`, so state 1. Reading anything else gives state 0.

Now follow the text `abaababab`. The teaching program prints the state after each letter: 1, 2, 3, 1, 2, 3, 4, 3, 4. State 4 appears twice, so the pattern ends at positions 6 and 8.

![Five states from 0 to 4 joined by arrows labelled a, b, a, b, with two arrows going back.](img/06.svg)

> [!pause] In state 4, you read `a`. Predict the next state before looking at the table.
> <details class="answer">
> <summary>Answer</summary>
>
> State 3. The text ends in `ababa`, and its longest beginning-of-pattern at the end is `aba`, overlapping the match just found.
>
> </details>

### Building one row by hand

Rows are easy to fill once you see the copying. Take `abab` again, with prefix function 0, 0, 1, 2.

1. **Row 0.** Only `a` extends, to state 1. Every other letter stays at 0.
2. **Row 1.** The next wanted letter is `b`, so `b` goes to 2. The longest border of `a` is empty, so copy row 0 for the rest. That is why `a` goes to 1.
3. **Row 2.** The wanted letter is `a`, going to 3. The longest border of `ab` is empty, so copy row 0. Then `b` goes to 0.
4. **Row 3.** The wanted letter is `b`, going to 4. The border of `aba` is `a`, so copy row 1. Then `a` goes to 1.
5. **Row 4.** Nothing is wanted. The border of `abab` is `ab`, so copy row 2 whole. That gives `a` to 3 and the rest to 0.

Compare these with the table above. Each row costs one copy and at most one change.

> [!why] A row is the old answer with one correction
> When a letter does not extend the match, the machine behaves as the shorter border would. Only the wanted letter behaves differently. So a row is a copy plus one edit.

### The precise version

For a pattern p of length m over an alphabet of size σ, build a table `go[k][c]` for 0 ≤ k ≤ m and every letter c:

1. If k < m and `p[k] = c`, then `go[k][c] = k + 1`.
2. Otherwise, if k = 0, then `go[k][c] = 0`.
3. Otherwise `go[k][c] = go[pi[k−1]][c]`.

To scan a text, start in state 0 and set `state = go[state][c]` for each letter. Report a match whenever the state is m.

### Why it works

**Claim.** After reading any text, the state is the length of the longest beginning of p that ends the text.

**Idea.** A new letter can only extend a beginning that already ended the text, and those are the current state and its borders.

1. **Start.** Before reading, the state is 0, which is correct.
2. **What can the new answer be?** A beginning of length L > 0 ending at the new letter is a beginning of length L − 1 ending the old text, followed by c. So L − 1 is the current state k or a border of it.
3. **Longest first.** If p[k] = c and k < m, then L = k + 1 is possible and nothing longer can be. That is rule 1.
4. **Otherwise.** The answer is the same as if we were in state `pi[k−1]`, the longest border, because all shorter candidates are borders of it. That row of the table has already been built, since `pi[k−1] < k`. That is rule 3.
5. **No border left.** In state 0 with the wrong letter, nothing matches. That is rule 2.

State m also uses rule 3, so scanning continues after a match and finds overlaps.

### What it costs

Building the table takes O(m · σ) time and memory, since each cell is filled in constant time. For m = 10⁵ and 26 letters that is 2.6 million integers, about 10 MB. Scanning then costs exactly one table look-up per letter, with no inner loop.

The textbook construction that compares strings directly for every cell takes O(m³σ), which is only fine for tiny patterns. Using `pi` removes that cost.

### C++20 code

The teaching program shows the states for `abab`.

{{code: STR-02/teach06.cpp}}

The whole scan is the one line that updates `state`. Everything difficult happened while building the table, which comes next.

{{code: STR-02/strings.hpp region=automaton}}

The three branches are the three rules. The loop visits states in increasing order, so the row for `pi[k−1]` exists when it is needed. Letters are limited to `a` to `z`.

### A bigger example

#### Example problem E1 · Keep the word out

You have a string s of length n, and a word p of length m. Change as few letters of s as possible so that p occurs nowhere. Letters are lower case.

**Small case.** `s = ababa`, `p = aba`. The word occurs at 0 and 2, sharing the middle `a`. Changing index 2 to `b` breaks both. One change.

**Why greedy is tempting and risky.** Changing the last letter of each occurrence, from left to right, works here but gives no help when the choice of new letter creates a fresh occurrence.

**The state.** Build the string letter by letter. The only thing the future needs is the automaton state. Let `best[k]` be the fewest changes so far that leave the automaton in state k.

```pseudo
best[0] ← 0, all others ← infinity
for each letter x of s
    next[*] ← infinity
    for each state k with best[k] finite
        for each letter c
            k2 ← go[k][c]
            if k2 < m
                next[k2] ← min(next[k2], best[k] + (c ≠ x ? 1 : 0))
    best ← next
answer ← min over k of best[k]
```

**Why it is right.** Every candidate string is a path through the states. Forbidding state m removes exactly the strings that contain p. The minimum over paths is taken one letter at a time, which is safe because two paths in the same state have the same possible futures.

**Cost.** O(n · m · σ). For n = 1000, m = 50 and 26 letters that is 1.3 million steps.

**Trace of the small case.** For `ababa` and `aba`, the states are 0, 1 and 2. After `ab` with no change, `best[2] = 0`. Reading the third letter `a` would complete the word, so that move is dropped. Writing `b` instead costs 1 and returns to state 0. The rest of the string can then be kept, so the answer stays 1.

**Counting instead.** For the password story, replace "minimum of changes" with "number of ways" and add instead of taking the minimum. It is the same table. Take the sums modulo the number the statement gives.

### Variants

**Only two arrays.** KMP gives the same states without the table, by falling back as needed. Use KMP for a single long pattern and a large alphabet. Use the table when you revisit the same state many times, as in dynamic programming.

**Removing letters.** Keep a stack of states. Typing a letter pushes `go[top][c]`. Deleting pops. No state is ever recomputed.

**Many forbidden words.** The same idea over a tree of all words is the Aho–Corasick automaton, taught in the lesson on suffix arrays and Aho–Corasick (STR-04).

> [!booknote]
> In CLRS the pattern is indexed from 1 and the transition function is called delta. Its "suffix function" is the longest beginning of the pattern that ends a given string. That is exactly the state here.

### Mistakes and misconceptions

> [!watch] Stopping the table at state m − 1
> The pattern `aa` has the states 0, 1 and 2. State 2 means "found", and the text goes on from there. Without a row for it, the next letter reads outside the table. For `aaa` you need this row to find the second match. Make `m + 1` rows, and fill the last one from its border.

> [!watch] Returning to state 0 after a mismatch
> From `aba`, reading `a` still leaves `a` matched. Sending it to 0 misses matches such as `abaabab`.

> [!watch] Copying from the wrong row
> The row to copy is `pi[k−1]`, not k − 1. They differ for most patterns.

> [!watch] Letting the table grow with the text
> You reserve one row for each letter of the text and run out of memory for `10^7` letters. But a state says only how much of the **pattern** has been read. A pattern of 1000 letters needs 1001 rows with 26 entries, about 100 KB. A longer text costs time, no memory.

> [!watch] Adding into the forbidden state
> You count strings that do **not** contain the pattern. State `m` means "it has occurred". If you add ways into it and go on, these strings are counted too: for `ab` and length 2 you get 4 instead of 3. Leave out every arrow that leads to state `m`.

> [!watch] A table for a huge alphabet
> With 10^5 different symbols and a pattern of 10^5 symbols, the table has 10^10 cells. For 26 letters it would be harmless. If the symbols are numbers, use KMP, which needs only the prefix function, or store only the arrows that do not lead to 0.

> [!watch] Forgetting that equal states share futures
> If a problem needs other information, such as a running sum, add it to the DP state. The automaton state alone is then not enough.

### Check yourself

**1. For** `aaa`**, give the row of state 3.**

<details class="answer">
<summary>Answer</summary>

On `a` the state is 3, since the text still ends in `aaa`. On any other letter it is 0.

</details>

**2. How many states does a pattern of length 10 have?**

<details class="answer">
<summary>Answer</summary>

11, from 0 to 10: one for each number of matched letters, including none.

</details>

**3. Why can row k be copied from row** `pi[k−1]`**?**

<details class="answer">
<summary>Answer</summary>

When the next letter does not extend k, the candidates are the borders of the matched part, and the row of the longest border already answers that question.

</details>

**4. What changes if you count strings that contain p at least once?**

<details class="answer">
<summary>Answer</summary>

Make state m absorbing: once there, every letter keeps you there. Then read the number of ways in state m.

</details>

**5. The text is read from a stream and never stored. Does matching still work?**

<details class="answer">
<summary>Answer</summary>

Yes. Only the current state is kept, a single number, and no old letter is needed.

</details>

**6. When is KMP better than the table?**

<details class="answer">
<summary>Answer</summary>

When the alphabet or the pattern is large and each state is visited only along the text, because KMP uses O(m) memory.

</details>

### Change one thing

Change the pattern to `aaab`. Predict the row of state 3 on `a`. The text ends in `aaaa`, whose longest beginning of `aaab` is `aaa`, so the state stays 3.

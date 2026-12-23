---
id: STR-03.05
title: "The prefix-function automaton"
level: L5
hard: false
prereqs: [STR-03.04, STR-02]
cues: ["pattern in a very long generated string", "composing automaton transitions", "string built by rules", "prefix function automaton"]
---

> [!story]
> A program builds a text by rules: `X1 = "a"`, `X2 = X1 + "b" + X1`, `X3 = X2 + "c" + X2`, and so on. After 60 rules the text has more than 10¹⁸ letters. You must count how often a short word occurs inside it. The text cannot be written down, let alone read.

[[STR-02.06]] built the matching **automaton**: a table that says, from each state and letter, the next state. It reads one letter at a time. Here the letters are far too many, but they are very repetitive. The trick is to summarise a whole **block** of text at once.

### A quick recall

For a pattern p of length m, the state is the number of letters of p matched at the end of the text so far. States run from 0 to m. Reading letter c moves state k to `go[k][c]`. A match ends whenever the new state is m. The table takes O(26m) to build from the prefix function.

{{code: STR-03/str3.hpp region=automaton}}

This version keeps a variable `back`, the state reached by the longest border, and copies that row. It fills the same table as the version in STR-02.06.

### The picture

> [!picture] A handover sheet at the turnstile
> The turnstile guard from STR-02.06 holds one card with the number of letters matched. A long queue is split into groups. For every group, someone writes a sheet in advance: "if you start this group with card q, you end with card q′, and the alarm rings h times". Now the guard handles a whole group by reading one line.
>
> | At the turnstile | In the method |
> |---|---|
> | the card q | the automaton state |
> | a group of people | a block of letters |
> | the sheet for a group | the arrays `to` and `hits` |
> | two groups one after the other | two blocks joined |
> | the alarm ringing | an occurrence of the pattern |

### Check a joined block by hand

Take `aba` again, and the block `ab` twice, starting from state 0. The text is `abab`. Letter by letter the states are 1, 2, 3, 2, with one hit. From the sheet: `ab` takes 0 to 2 with 0 hits. Then `ab` takes 2 to 2 with 1 hit. Together 0 to 2 with 1 hit. ✓

The hit happened **across the seam**, and yet no letter was read twice. The state 2 carried everything that the second block needed to know about the first.

### Where the picture breaks

A sheet for real people depends on who they are and when they arrive. A block's sheet depends only on its letters, so one sheet serves every copy of the block, however often it appears.

### The idea in plain words

A block of text is a function on states. Feed it a starting state and it returns an ending state and a number of matches. Two blocks in a row are two functions, one after the other. So the sheet of the joined block comes from the two smaller sheets, without reading a single letter again.

### A tiny example by hand

The pattern is `aba`, so there are four states, 0 to 3.

{{trace: STR-03/05.trace.md}}

Look at block `ab` from state 2. State 2 means the text before the block ended in `ab`. Block `a` takes state 2 to 3 and counts one match. Block `b` then starts from 3 and ends in 2 with no hit. So `ab` from state 2 ends in 2 with 1 hit.

The last column is `abaaba`, made from `aba` twice. From state 0 it ends in 3 with 2 hits. They are the two copies. From state 2 it has 3 hits, since the earlier `ab` completes one more.

![Block A turns state q into a middle state, block B turns the middle state into the final state, and the hits of both add up.](img/05.svg)

> [!pause] How many hits does `aba` give from state 2?
> <details class="answer">
> <summary>Add the two halves</summary>
>
> 2. The block `ab` gives 1 hit and ends in state 2. Then `a` reaches state 3 and gives 1 more.
>
> </details>

### The precise version

A **block** is a pair of arrays indexed by state q from 0 to m:

- `to[q]`: the state after reading the whole block, starting in q.
- `hits[q]`: the number of occurrences that **end** inside the block, starting in q.

For a single letter c, `to[q] = go[q][c]`, and `hits[q]` is 1 if `to[q] = m`, else 0.

For A followed by B, for every q:

$$\text{to}[q] = B.\text{to}[\,A.\text{to}[q]\,], \qquad \text{hits}[q] = A.\text{hits}[q] + B.\text{hits}[\,A.\text{to}[q]\,]$$

In words: run A from q, then run B from wherever A stopped.

{{code: STR-03/str3.hpp region=block}}

### Why it works

The idea in one breath: the state after reading A is all that B needs to know about A.

1. Reading a text letter by letter, the state after any prefix is the longest matched beginning of p. That was proved in STR-02.06.
2. Therefore reading AB from q is reading A from q, then B from the state reached.
3. An occurrence ends at exactly one position, so it ends inside A or inside B, never both. That covers matches that **cross** the join: they end in B and are counted by B, from the state that remembers the tail of A.
4. So the counts add.

Joining is **associative**: (AB)C and A(BC) give the same sheet, as both describe the same letters. That is why you can join in any order, even by repeated doubling.

### What it costs

One join takes O(m). A letter block takes O(m) to build. A text described by r rules costs O(r · m) time plus the table. Store `to` and `hits` only for the blocks still needed. The length of the text no longer appears.

The counts grow fast. A block of 2⁶⁰ letters can hold about 10¹⁸ occurrences, which fits in 64 bits. Beyond that, take them modulo the number the statement gives.

### A bigger example

#### Example problem E1 · The doubling word

Given a pattern p and letters `c1, c2, …, ck` with k at most 60: start with `w1 = c1`. Then `w_i = w_(i−1) + c_i + w_(i−1)`. Count occurrences of p in `w_k`.

**Read it.** The length of `w_k` is 2^k − 1, up to about 10¹⁸. Writing it out is hopeless.

**The tool.** Keep the sheet of the current word. The next word is that sheet, then one letter, then the same sheet again.

{{code: STR-03/05.cpp}}

The answer is `hits[0]` of the last block, since the text begins with nothing matched.

**A small check.** With p = `a` and letters `aaa`, the words are `a`, `aaa`, `aaaaaaa`. The last has 7 letters and 7 occurrences.

**Cost.** 60 rules times two joins of size m. With m = 1,000 that is about 120,000 operations.

**Why not KMP directly?** KMP on 10¹⁸ letters would take years. The block method does the work of one copy of each piece.

#### The sheets of the doubling word, step by step

Take p = `aa` and letters `a a a`. There are three states, 0, 1 and 2. A letter block for `a` has `to` = 1, 2, 2 and `hits` = 0, 1, 1.

| Block | Letters | to[0], to[1], to[2] | hits[0], hits[1], hits[2] |
|---|---|---|---|
| w1 | a | 1, 2, 2 | 0, 1, 1 |
| w1 + a | aa | 2, 2, 2 | 1, 2, 2 |
| w2 = w1 + a + w1 | aaa | 2, 2, 2 | 2, 3, 3 |

The second row joins `a` with `a`. From state 0, the first `a` gives 0 hits and state 1. The second gives 1 hit from state 1. So `hits[0]` is 1. The third row joins that with `w1`. From state 0 the `aa` part gives 1 hit and state 2, and the last `a` adds 1. The total is 2, which is right, since `aaa` holds `aa` twice.

Notice that the table never grows. Each new word needs three numbers for `to` and three for `hits`, however long the word has become.

### Other uses of the same sheet

**Very long text with a repeated block.** To find how many times p occurs in a word w written t times, build the sheet of w once and join it with itself by doubling, as fast exponentiation does. This takes O(m log t).

```pseudo
result ← sheet of the empty block
power ← sheet of w
while t > 0
    if t is odd: result ← join(result, power)
    power ← join(power, power)
    t ← t / 2
answer ← result.hits[0]
```

The loop runs about log₂ t times. For t = 10¹² that is about 40 rounds. Joining is associative, so splitting the copies into powers of two gives the same sheet as joining one copy at a time.

**A tree of queries.** Store sheets in a segment tree over the letters of a text that changes. Each node joins its children. One letter update costs O(m log n). The root then gives the count after any edit. This works when m is small.

**Counting strings, not occurrences.** To count how many strings of length 10¹⁸ avoid p, you need a sum over all letters at each step, not one fixed text. That is the DP of STR-02.06 raised to a huge length, done with matrix multiplication on an m × m matrix.

### Mistakes and misconceptions

> [!watch] Adding the second block's hits from the wrong state
> For p = `ab`, block `a` then block `b` has one match. Using `B.hits[q]` instead of `B.hits[A.to[q]]` gives 0.

> [!watch] Joining in the wrong order
> A then B has 1 hit of `ab`. B then A has 0. The order of the two arguments matters.

> [!watch] Forgetting the middle state for `to`
> After `ab` the state is 2. Writing `to[q] = B.to[q]` gives 0.

> [!watch] Doubling the hits of one block
> For p = `ab` and `ba` repeated twice, the answer is 1. Twice the hits of `ba` from state 0 gives 0, because the match crosses the join.

> [!watch] Only testing the final state
> In `aaa`, the pattern `a` occurs 3 times. Looking only at the last state sees 1.

> [!watch] Counting in int
> A block of 2⁴⁰ copies of `a` has 1,099,511,627,776 hits. A 32-bit integer keeps 0.

> [!watch] Keeping only the sheet from state 0
> A block will later be joined **after** other text, which may leave it in any state. Store the whole array for q from 0 to m.

### Check yourself

**1. What is the sheet of an empty block?**

<details class="answer">
<summary>Think about doing nothing</summary>

`to[q] = q` and `hits[q] = 0` for every q. It is the neutral element of joining.

</details>

**2. For** `aa` **and the letter** `a`**, what are** `to` **and** `hits`**?**

<details class="answer">
<summary>Three states</summary>

`to` is 1, 2, 2 and `hits` is 0, 1, 1.

</details>

**3. Why are matches that cross a join counted once?**

<details class="answer">
<summary>Ask where a match ends</summary>

Each occurrence ends at one position, which lies in one of the two blocks.

</details>

**4. How long does building the block for a word of length L take?**

<details class="answer">
<summary>One join per letter</summary>

`O(L · m)`: for each of the `m + 1` states, the word is read once.

</details>

**5. You have 10⁵ different rules, m = 1,000. How much memory if you keep every sheet?**

<details class="answer">
<summary>Count the numbers</summary>

About 10⁵ · 2 · 1,001 numbers. With a 4-byte `to` and 8-byte `hits` this is 1.2 GB. Drop sheets that are no longer needed, or use a smaller m.

</details>

**6. What if the pattern is too long for this, say m = 10⁵ and many rules?**

<details class="answer">
<summary>Only the edges of a block matter</summary>

Then keep, for each block, its first and last m − 1 letters and count crossing matches at each join with KMP. That is a different method with its own cost.

</details>

### Change one thing

Change E1 so that `w_i = w_(i−1) + w_(i−1) + c_i`. Which join changes? Now both copies sit side by side, and the letter comes at the end. Write the new line, and check `p = aa` with letters `aaa` by hand: the words are `a`, `aaa` and `aaaaaaa`.

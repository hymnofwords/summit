---
id: STR-04.07
title: "Building the Aho–Corasick automaton"
level: L6
hard: false
prereqs: [STR-04.06]
cues: ["Aho-Corasick", "many patterns at once", "failure links", "trie automaton", "multi pattern matching"]
---

> [!story] The proofreader with 100 forbidden words
> A proofreader looks for 100 forbidden words in a long text at the same time. She does not read the text 100 times. She keeps one finger on the text and one thought in her head: "What are the longest letters I have just read that could be the beginning of a forbidden word?" With each letter she adjusts this thought.
>
> If the present word fails, she does not start from zero. The last letters she has read may already be the beginning of **another** word. This jump is the heart of the machine.

### The picture: a tree with emergency exits

> [!picture] What is left if it does not go on?
> All words form a tree of beginnings (a trie). From each node there is an emergency exit to the longest ending that also stands in the tree.
>
> | For the proofreader | In the program |
> |---|---|
> | the beginnings of all forbidden words | the nodes of the trie |
> | "I have just read `she`" | the present node |
> | the emergency exit: "at least `he` still counts" | `link` |
> | reading on with a letter | `next[v][c]` |
> | nothing fits any more | the root, node 0 |

![Links are built breadth first, shortest strings first.](img/build.svg)

### The idea in plain words

It is the prefix function ([[STR-02.03]]) for many patterns at once. There, one asks for the longest proper ending that is also a beginning **of the same** word. Here it may be a beginning of **any** word. Build the exits from short to long nodes, because each exit leads to a shorter node.

### A tiny example by hand

The patterns he, she, his, hers:

{{trace: STR-04/build.trace.md}}

From `she`, the exit leads to `he`: if you have read `she`, you have also read `he`.

> [!pause] Predict first
> What is the exit of `sh` if `he` is not in the list?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Then `h` is still there because of `his` and `hers`. The exit stays `h`. Without all three, it would be the root.
>
> </details>

### The precise version

A trie with a node for each beginning ([[STR-03.01]]). For a node `v` with the word `w`:

- `link[v]` = the node of the longest proper ending of `w` that is a node,
- `next[v][c]` = the node of the longest ending of `w + c` that is a node. If the child exists, it is the child itself.

Built breadth first, for the node `v` and each letter `c`:

- The child `u` exists: `link[u] = next[link[v]][c]` (for `v` = root: `link[u]` = root).
- It does not exist: `next[v][c] = next[link[v]][c]`.

{{code: STR-04/build.teach.cpp region=solve}}

### Why it works

**The exit of a child.** The wanted ending of `w + c` consists of an ending of `w`, followed by `c`. The longest possible ending of `w` that lies in the tree and can be continued is found by `next[link[v]][c]`: by definition, that is the longest ending of "exit word + c" in the tree.

**The missing edge.** If `w + c` is not in the tree, its longest ending in the tree is a proper one. By the same argument it is `next[link[v]][c]`.

**The order.** `link[v]` has a smaller depth than `v`. In breadth-first order, everything needed there is already finished.

**In one breath.** Whoever knows the exit of the parent, knows the exit of the child: one more letter.

**Check on the tiny example.** `she`: the parent `sh` has the exit `h`, and from there `e` leads to `he` ✓.

### What it costs

With `M` letters in all patterns together and an alphabet of size `A`: `O(M·A)` time and memory. In a local run, 100,000 random patterns with 10 letters each gave 707,625 nodes. With 26 integers per node that is 74 MB. Building them, reading a text of 10^6 letters and counting took 0.19 seconds in all.

### Example problem E1: the exits

> **Problem.** For each pattern, print the length of its longest proper ending that is the beginning of some pattern.
>
> Limits in the local tests: `m ≤ 7`, lengths `≤ 4`.
>
> Example: a single pattern `a` gives 0.

**From first reading to a plan.** "Many patterns at the same time", or "words must not contain any of these pieces". The machine is the first building block; what is counted or decided on its nodes comes afterwards.

**Testing.** For each pattern, compare each ending with the set of all beginnings.

{{code: STR-04/build.contest.cpp region=snippet}}

### A second machine in full

The patterns `a`, `ab`, `bab`, `bc`, `caa` over the letters a, b, c:

| node | exit | with a | with b | with c |
|---|---|---|---|---|
| root | — | a | b | c |
| a | root | a | ab | c |
| b | root | ba | b | bc |
| c | root | ca | b | c |
| ab | b | ba | b | bc |
| ba | a | a | bab | c |
| bc | c | ca | b | c |
| ca | a | caa | ab | c |
| bab | ab | ba | b | bc |
| caa | a | a | ab | c |

Look at `ab` with the letter `c`. `abc` is not in the tree. The exit is `b`, and from there `c` leads to `bc`. So a whole pattern begins in the middle of what was read. And compare the rows of `ab`, `bab` and `b`: they are equal except for the exit. A node without children behaves exactly like its exit.

> [!pause] Quick check
> The text is `caab`. Which states are visited?
>
> <details class="answer">
> <summary>Answer</summary>
>
> c, ca, caa, ab.
>
> </details>

### Two ways to walk

**The complete table** (as here): each letter costs exactly one look-up. Memory `A` numbers per node.

**Only the exits:** keep just the real children, for example in a small map. When reading a letter: as long as there is no child with it, go to the exit. On the average over the text, that is `O(1)` per letter: each step down lengthens the word by one, and each exit shortens it by at least one. But be careful: this average holds for **one** text. If the text branches (a tree of texts) or is undone, the bill no longer works out. Then use the complete table.

For a large alphabet, there is a middle way: persistent arrays, in which the row of `v` is a copy of the row of its exit with a few changes ([[DS-13]]).

**An example with exits only.** The pattern `aaab` and the text `aaaac`. After three letters: `aaa`. The fourth `a`: there is no child, so go to the exit `aa`, and from there with `a` to `aaa`. The `c`: exits `aa`, `a`, root, and there it is not found either. Four steps for one letter! But before, the word had grown letter by letter, and these steps can be used up only once. If the text were a tree with a thousand branches after `aaaa`, each branch would pay the four steps anew.

**What a machine is worth.** Count the words over a and b that contain neither `aa` nor `bab`. The nodes are root, a, aa, b, ba, bab. Forbidden are aa and bab. From `a`, only `b` is allowed, and it leads to the node `b`. From `b`, both: `b` and `ba`. From `ba`, `a` ends with `aa` and `b` gives `bab`: a dead end. So there are 2 words with one letter, 3 with two (`ab`, `ba`, `bb`), and from three letters on always 4. For longer lengths, no word has to be written down. More in [[STR-06.02]].

### New patterns while reading

After `build()`, no pattern can be added. If patterns arrive between the texts, keep several machines with the sizes 1, 2, 4, 8, … patterns. A new pattern forms a machine of the size 1. If there are two of the same size, throw both away and build one of double size, as in adding 1 to a binary number. Each pattern takes part in at most `log2 m` constructions, and a text is read by at most `log2 m` machines. Deleting: a second set of machines for deleted patterns, and subtract its numbers. This works for counts, not for "the first occurrence".

### Marks on the nodes

A pattern occurs with its last letter at the present place if its node lies on the chain of exits of the present node (including itself). So mark:

- `end[v]`: how many patterns end here,
- `total[v] = end[v] + total[link[v]]`: how many patterns end at this place in all, calculated in breadth-first order,
- `exitWord[v]`: the nearest node on the chain at which a pattern ends. With it, one can list all matches without empty steps.

**"The text must not contain any pattern"** means: never enter a node with `total > 0`. With that, the machine becomes a state machine for DPs ([[STR-06.02]]). The state is "node", and the number of states is at most `M + 1`.

### Where the picture breaks

> [!picture] Where the proofreader differs
> A human remembers whole words. The machine remembers only one node.
>
> | The picture suggests | What is true |
> |---|---|
> | the present node is the word just read | it is only the longest **useful** ending of the text |
> | an exit means failure | it is a normal step; at each place, all exits are possible matches as well |
> | the exits form a second trie | they form a tree, but each one leads to the root, with other edges |
> | new words can be added any time | after building, a new word can change many exits; for that, there is a trick with `log` machines |

### Mistakes and misconceptions

> [!watch] Inserting words after `build()`
> Insert `a` and `b`, build, and then insert `ab`. From node `a`, the missing edge for `b` already leads to node `b`. `insert` takes it for a child, and `ab` ends in the node of `b`. From now on each single `b` counts as `ab`. Insert everything first, then build once.

> [!watch] The exits in depth-first order
> When `she` is reached, `he` may not be finished yet. The result depends on the order of the words.

> [!watch] Children of the root with an exit to themselves
> For `v` = root, `next[link[v]][c]` would be the child itself: an endless loop. The code treats this case separately.

> [!watch] A reference into a growing vector
> `next[v][c] = fresh()` can be wrong, since `fresh` moves the table while the left side has already been calculated. That is why the code uses a variable `u` in between.

> [!watch] Only `end[v]` checked
> If you stand at `she`, `he` has also been found. Without the exit chain, it is overlooked.

> [!watch] Capital letters and digits
> `'A' - 'a'` is -32 and `'7' - 'a'` is -42. The program writes in front of the array, often without a crash, and some exits are changed. Read which characters may occur. For letters of both cases, map to 0 to 51.

> [!watch] Underestimating the memory
> A million nodes with 26 `int` each are 104 MB, before exits and counters are added. With 52 letters it is 208 MB. Compute the total length of all patterns first. If it is too large, store only existing children, for example in a sorted list.

### Check yourself

**1. Compute by hand.** The patterns `ab`, `ba`. The exits of `ab` and `ba`?

<details class="answer">
<summary>Answer</summary>

`ab` has the exit `b`, because `b` begins `ba`. `ba` has the exit `a`, which begins `ab`.

</details>

**2. Compute by hand.** For the same patterns, `next[ab][a]`?

<details class="answer">
<summary>Answer</summary>

`ba`. After `ab` no longer word goes on with `a`, so the machine takes the exit to `b` and reads `a` from there.

</details>

**3. Predict.** What is the exit of each node if there is only one pattern?

<details class="answer">
<summary>Answer</summary>

The value of the prefix function: the longest proper ending that is also a beginning of this one pattern.

</details>

**4. True or false.** The depth of the exit is always smaller than that of the node.

<details class="answer">
<summary>Answer</summary>

True, except for the root. The exit is a proper ending of the node's word, so it is shorter.

</details>

**5. Find the bug.** A program computes `link[u] = next[link[v]][c]` **after** it has set the missing edges of `u`.

<details class="answer">
<summary>Answer</summary>

The missing edges of `u` need `link[u]`. The order is: first the exit, then the edges. In breadth-first order it is right by itself.

</details>

**6. What changes if.** the patterns are read from right to left?

<details class="answer">
<summary>Answer</summary>

Reverse them all and also the text. Then the machine finds words from behind. That is useful for "for each place: which pattern **begins** here?"

</details>

**7. Explain it back.** Why is the exit of the parent enough to find the exit of the child?

<details class="answer">
<summary>Answer</summary>

Every ending of `w + c` is an ending of `w` with `c` attached. The best ending of `w` in the tree is what the exit of the parent stands for.

</details>

### Change one thing

The patterns contain a joker `?` for exactly one arbitrary letter each. Predict whether the machine can be used.

Not directly: a joker would branch into 26 letters. But split the pattern into the pieces between the jokers. Look for all pieces with the machine. For each match of a piece, add 1 to the place at which the whole pattern would have to begin. Where all pieces have been counted, the pattern occurs.

### Quick recap

- Trie plus exits: the longest ending that lies in the tree.
- Breadth first: `link[child] = next[link[parent]][c]`.
- Missing edges are copied from the exit.
- One look-up per letter; `O(M·A)` memory.
- Matches at a place: all marked nodes on the exit chain.

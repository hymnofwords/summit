---
id: STR-05.01
title: "Suffix automaton (building it, distinct substrings, occurrences, longest common substring)"
level: L7
hard: false
prereqs: [DP-08]
cues: ["suffix automaton", "SAM", "distinct substrings online", "longest common substring", "occurrence counts of substrings", "suffix link tree"]
---

> [!story] The gatekeeper who remembers every phrase
> A gatekeeper at a long manuscript is asked, all day, whether some phrase appears in it. Keeping every phrase on file is hopeless: a manuscript of a hundred thousand letters holds about five billion of them.
>
> But the gatekeeper notices something. Many phrases always show up together: wherever one ends, the other ends too. Such phrases can share one file card. Surprisingly, fewer than two hundred thousand cards are enough for the whole manuscript, and new pages can be added one letter at a time.

The **suffix automaton** of a string is the smallest machine that accepts exactly its suffixes. Every substring is a path from the start state, so it answers substring questions by walking. It has at most about `2n` states and `3n` edges, and it is built **online**: append a letter, update the machine.

It does the work of a suffix array in many problems, often with shorter code, and it handles a growing text, which the array cannot.

### The picture: one card per family of endings

> [!picture] A card for phrases that end together
> Each card holds a run of suffixes of one longest phrase, and points to the card with the next shorter ending.
>
> | At the gate | In the program |
> |---|---|
> | a phrase | a substring |
> | a file card | a state |
> | the longest phrase on the card | `len` |
> | the card for the shorter endings | the suffix link |
> | reading one more letter | a transition |

![Substrings that end at the same places share one state.](img/sam.svg)

### The idea in plain words

For a substring `w`, let `ends(w)` be the set of positions where occurrences of `w` end. Two substrings with the **same set** can never be told apart by what follows them, so they live in one state.

Two facts make this small. First, the strings in one state are suffixes of the longest one, with consecutive lengths. Second, two end sets are either nested or disjoint. So the states form a tree under the relation "drop letters from the front until the end set grows". That tree edge is the **suffix link**.

### A tiny example by hand

Take the string `abb`. Its substrings are `a`, `b`, `ab`, `bb`, `abb`: five of them.

> [!pause] Before the table: predict
> Do `b` and `ab` always end at the same places?

> [!pause] Predict first
> How many states will `abb` have, counting the root?

<details class="answer">
<summary>Then check</summary>

Five: the root, `A`, `B`, `C` and the clone `D`.

</details>

{{trace: STR-05/sam.trace.md}}

No. `ab` ends only at position 2, while `b` ends at positions 2 and 3. So `b` needs a state of its own: that is the **clone** created when the second `b` arrives.

### The precise version

Each state stores `next` (one edge per letter), `link` and `len`. Appending letter `c`:

First create `cur` with length one more than the previous whole string. Walk from `last` along suffix links, adding a `c` edge to `cur` wherever there is none.

If the walk falls off the root, `cur` links to the root. Otherwise it reached a state `p` that already has a `c` edge to some `q`. If `q.len == p.len + 1`, then `cur` links to `q`.

If `q` is longer, it mixes strings that now end in the new position with strings that do not. Split it: make a **clone** of `q` with length `p.len + 1`, redirect the edges from `p` and its links that pointed to `q`, and make both `q` and `cur` link to the clone.

{{code: STR-05/sam.teach.cpp region=solve}}

Rules to remember:

1. **Copy a state before pushing it:** the vector may move while you hold a reference.
2. **A clone keeps the edges and link of the original,** only the length changes.
3. **Distinct substrings** are the sum of `len - len(link)` over all states except the root.
4. **Reserve about two states per letter.**

### Why it works

**In one breath.** Appending a letter adds the new end position to exactly the states of the suffixes of the new string, and at most one state has to be split to keep the sets consistent.

**In more detail.** After appending, the strings whose end sets change are exactly the suffixes of the new string. Those that did not occur before get the new state `cur`: they are reached by walking links from `last` while no `c` edge exists. The first suffix that did occur before is `p` followed by `c`, of length `p.len + 1`. If the state `q` it leads to has no longer string, every member of `q` is a suffix of the new string, so all gain the new position together and `q` stays one state. If `q` has a longer string, that longer string is not a suffix of the new one (otherwise the walk would have stopped earlier), so it does not gain the position. The short and long members now have different end sets, and the clone separates exactly the short ones. No other state changes.

For the size: each letter adds at most two states, so there are fewer than `2n` states. A counting argument over longest paths bounds the edges by `3n`.

**Check on the tiny example.** In `abb`, the state for `B` held `b` and `ab`. When the second `b` arrived, `b` gained position 3 and `ab` did not, so `b` moved to the clone. The five substrings are then `1 + 1 + 2 + 1 = 5`. ✓

### What it costs

Building takes `O(n)` states and `O(n)` amortised link steps. Each state here stores 26 integers, about 112 bytes, so `2·10^5` states use about 22 MB and `2·10^6` states about 220 MB. With a large alphabet, replace the array by a `map` and pay a logarithm.

| task | time after building |
|:---|:---|
| is `p` a substring | `O(length of p)` |
| distinct substrings | `O(states)` |
| occurrences of a pattern | `O(length of p)` after one pass |
| longest common substring with `t` | `O(length of t)` |

### Example problem E1: counting different pieces

> **Problem.** Print the number of different non-empty substrings of a string.
>
> Limits: `n ≤ 14` in the tests; `10^5` or more in contests, so the answer needs 64 bits.
>
> Example: `abb` gives 5.

**Plan.** Build the automaton and add `len - len(link)` over the states.

**Testing.** Compared with inserting every substring into a set, on alphabets of one to three letters so that clones happen constantly.

**Contest version.**

{{code: STR-05/sam.contest.cpp region=snippet}}

### Example problem E2: how often does each pattern occur?

The number of occurrences of a substring is the size of its end set. Mark the state reached after each prefix with 1. A state's set is its own mark, if any, plus the disjoint sets of the states that link to it. So process states from longest to shortest and add each count into its link. Clones start at zero, because no prefix ends there for the first time.

Then walk each pattern from the root: if the walk fails, the answer is 0, otherwise it is the count of the state reached.

{{code: STR-05/occ.teach.cpp region=solve}}

Sorting states by length costs a logarithm; a counting sort removes it when speed matters. The code was stressed against a direct scan of every starting position.

### Example problem E3: longest common substring

Build the automaton of the first string and read the second through it, keeping the state and the length of the longest suffix read so far that occurs in the first string. When the current state has no edge for the next letter, follow links, which drops letters from the front, until an edge exists or the root is reached. The length becomes the length of the state you moved to.

{{code: STR-05/lcs.teach.cpp region=solve}}

The length rises by at most one per letter and every link step lowers it, so the whole scan is linear. Trace `abab` against `babb`: the matched lengths are 1, 2, 3 and then 1, because `bb` does not occur, and the best is 3.

### Worked example: why the clone matters

Suppose the clone step is skipped and `cur` links straight to `q`. In `abb` the second `b` would link to the state holding `ab` and `b`. The formula then gives for `cur` the value `3 - 2 = 1`, counting only `abb`, and `bb` disappears from the total: the program prints 4 instead of 5. A tiny string over two letters exposes this at once, which is why random tests should use very small alphabets.

### The link tree

The suffix links form a tree rooted at the empty string. Many harder tasks are tree problems on it: the number of strings occurring at least `k` times is a sum over states whose subtree count is at least `k`; the longest substring of two different positions that do not overlap needs the smallest and largest end position in each subtree. Reversing the input string turns this tree into the suffix tree of the fourth lesson.

### When the suffix array is better

For the `k`-th smallest substring the automaton works too, by counting paths from each state, but with several independent texts or range queries over positions the suffix array with its LCP values is usually simpler. Choose the automaton when letters are appended or when you walk a second string against the first.

### Where the picture breaks

> [!picture] Where the cards differ
> The automaton stores families, not phrases.
>
> | The picture says | What to remember |
> |---|---|
> | one card per phrase | one state per end set |
> | cards never change | a state may be split |
> | the manuscript is fixed | letters can be appended but not removed |
> | any alphabet is free | 26 entries per state cost memory |

### Mistakes and misconceptions

> [!watch] Holding a reference while pushing the clone
> `auto& old = st[q]; st.push_back(old);` works for short words. When the vector is full, it moves to a new place, and `old` points to freed memory. The error comes only at certain lengths. Copy the state first, `State clone = st[q];`, or reserve `2n` states.

> [!watch] Redirecting only one edge to the clone
> For `aababb`, only the first edge to `q` is changed, and the loop stops. The count of substrings from the lengths is still 16, but the machine no longer accepts `bb`. Every state on the link path whose edge led to `q` must now lead to the clone. Go on **while** the edge points to `q`.

> [!watch] Not linking `q` to the clone
> When the state of `b` is split in `abb`, the old state `q` holds only `ab` from now on. Its link must go to the clone `b`, and so must the link of the new state. If `q` keeps its old link, its shortest string is counted wrongly, and `b` appears twice among the substrings.

> [!watch] Counting an occurrence for the clone
> In `abb` the letter `b` occurs twice. If the clone for `b` also starts with 1, the sum along the links gives 3. A clone only splits a set of strings and reads no new letter. Real states start with 1, clones with 0.

> [!watch] Adding up from short to long
> If the state `b` passes on its count before `abb` and `ab` have delivered theirs, it sends too little. Go through the states by falling length: sort by `len`, longest first, and add each count to its link.

> [!watch] The number of substrings in an `int`
> A text of 10^5 different-looking letters has up to 5·10^9 substrings, and `int` ends at about 2·10^9. The sum of `len[v] - len[link[v]]` turns negative, but only on large tests. Use `long long`.

> [!watch] Keeping the old length after following a link
> You match a second text and have 5 letters. The next letter does not fit, and you follow a link to a state whose longest string has 2 letters. The match now has 2 letters, not 5. Without `length = len[v]`, the longest common substring comes out too long.

### Check yourself

**1. Predict.** How many states, root included, for `aaaa`?

<details class="answer">
<summary>No clones are needed</summary>

Five: one state for each of `a`, `aa`, `aaa`, `aaaa`, plus the root. No clone is needed.

</details>

**2. True or false.** Every substring corresponds to a path from the root.

<details class="answer">
<summary>The defining property</summary>

True. Different substrings give different paths, since each edge carries one letter and no state has two edges with the same one.

</details>

**3. Find the bug.** `st.push_back(st[q]);` with no temporary.

<details class="answer">
<summary>The vector may grow</summary>

The argument refers into the vector that is just being resized. If it moves, the argument is freed memory. Copy the state into a variable first.

</details>

**4. What changes if....** you need the first position where each pattern occurs?

<details class="answer">
<summary>Store one number per state</summary>

Record the first end position when a state is created. A clone copies it from the original, since its strings ended there already.

</details>

**5. Compute by hand.** Distinct substrings of `abab`.

<details class="answer">
<summary>Add len minus link len</summary>

7: a, b, ab, ba, aba, bab, abab.

</details>

**6. Explain it back.** Why is one clone per letter enough?

<details class="answer">
<summary>Think about the first repeated suffix</summary>

Only the state reached from the first p with an edge can contain both suffixes and non-suffixes of the new string.

</details>

**7. Cost.** Is the `while` loop in `extend` constant per letter?

<details class="answer">
<summary>Think amortised</summary>

Not for every letter, but the total over the whole string is linear for a fixed alphabet.

</details>

### Change one thing

Several strings must share one automaton, to ask which of them contain a phrase. Predict. Before each new string set `last` back to the root, handle an existing edge as in the clone case without creating `cur`, and mark states with the string numbers as you go.

### Variants and extensions

- **Many strings.** Go back to the start state before each new string, and handle the case that the edge exists already.
- **The `k`-th smallest substring.** Count paths from each state, then walk down and skip whole branches ([[STR-04.06]]).
- **Segment tree merging on the link tree** for range occurrence queries.
- **Large alphabets.** Store the edges in a `map`. It costs a logarithm and saves much memory.

### What to practise next

- Draw the automaton of `abab` and check the count of 7.
- Implement occurrence counts and compare with a direct scan.
- Then read the palindromic tree, which uses the same link idea.

### Quick recap

- States are end sets.
- Links drop letters from the front.
- Clone when a state would mix old and new.
- Linear size, online.

---
id: STR-05.05
title: "Regular languages and pattern-matching automata"
level: L7
hard: false
prereqs: [STR-05.04]
cues: ["finite automaton", "regular language", "wildcard matching", "NFA simulation", "bitmask states", "KMP automaton DP", "count strings avoiding a pattern"]
---

> [!story] The inspector with many fingers
> An inspector checks labels against a template such as "starts with A, then anything, then ends with B". The word "anything" is the trouble: the inspector cannot know how much of the label it should cover.
>
> Rather than guess and go back, the inspector puts a finger on every place in the template that could be current, and moves all the fingers together as each letter is read.

A **finite automaton** reads a string letter by letter while holding one of finitely many states, and says yes or no at the end. The languages such machines accept are the **regular languages**: those described by concatenation, choice and repetition.

This is the theory under pattern templates, the prefix-function machine of single-pattern search, and many counting problems over strings.

### The picture: many places at once

> [!picture] A set of fingers on the pattern
> Every position that some choice could have reached stays marked.
>
> | For the inspector | In the program |
> |---|---|
> | the template | the pattern |
> | a finger | one live position |
> | all fingers together | a bitmask of states |
> | a finger passing the last symbol | acceptance |
> | anything | the `*` symbol |

![Guessing is replaced by keeping every possibility.](img/match.svg)

### The idea in plain words

A **deterministic** machine has exactly one next state for each state and letter. A **nondeterministic** one may have several, or may move without reading. It accepts if **some** run accepts.

We can run a nondeterministic machine directly by keeping the **set** of states it could be in. With at most 63 states the set is one 64-bit word.

### A tiny example by hand

Match `a*b` against `acab`. Position `i` means the first `i` pattern symbols are used up.

> [!pause] Before the table: predict
> Which positions are alive after reading `a`?

> [!pause] Predict first
> Is `acab` accepted?

<details class="answer">
<summary>Then check</summary>

Yes: after the final `b`, position 3, the end of the pattern, is alive.

</details>

{{trace: STR-05/match.trace.md}}

Positions 1 and 2: the `a` is used, and the star may already be skipped.

### The precise version

The pattern has `?` for any one letter and `*` for any run, possibly empty. Start with position 0 and take the **closure**: from a position holding `*`, the next position is also reachable for free. For each letter, a live position on `*` stays where it is; on `?` or the matching letter it advances. Then take the closure again. Accept when position `m` is alive at the end.

{{code: STR-05/match.teach.cpp region=solve}}

Rules to remember:

1. **Take the closure** before the first letter and after every letter.
2. **Scan positions from left to right** in the closure, so runs of stars chain.
3. **Position m is the accepting state.**
4. **One word holds up to 64 positions.**

### Why it works

**In one breath.** The set after reading a prefix is exactly the set of pattern positions that some way of matching that prefix can reach.

**In more detail.** By induction on the number of letters read. Before any letter, the reachable positions are 0 and those beyond leading stars, which is the closure. Assume the set is right for a prefix. A match of the prefix plus `c` either lets a star absorb `c`, staying at its position, or consumes `c` with a letter or `?`, advancing by one, and may then skip stars. Those are exactly the moves made. Acceptance means some match of the whole text ends with the whole pattern used.

The same set, seen as a single state, turns the machine into a deterministic one. That **subset construction** shows both kinds accept the same languages, at the price of up to `2^m` states.

**Check on the tiny example.** For `a*b` on `acab` the sets are `{0}`, `{1,2}`, `{1,2}`, `{1,2}`, `{1,2,3}`. ✓

### What it costs

Simulation costs `O(n · m)` for text length `n` and pattern length `m`, with `O(1)` words when `m < 64`. With many words and bit shifts it becomes `O(n · m / 64)`. The full deterministic machine matches in `O(n)` but may need exponentially many states.

| method | build | match |
|:---|:---|:---|
| backtracking | none | can be exponential |
| state set | none | `O(nm)` |
| deterministic table | up to `2^m` | `O(n)` |

### Example problem E1: template check

> **Problem.** Given a pattern with `?` and `*` and a text, say whether the whole text matches.
>
> Limits: pattern length `≤ 7`, text `≤ 10` in the tests; the method allows patterns up to 62 symbols.
>
> Example: pattern `a*b`, text `acab`: YES.

**Plan.** Simulate the set of positions.

**Testing.** Compared with the two-dimensional table over pattern and text prefixes.

**Contest version.**

{{code: STR-05/match.contest.cpp region=snippet}}

### Example problem E2: strings that avoid a word

Count strings of length `n` over `k` letters that never contain `p`. Make a deterministic machine whose state is the length of the longest prefix of `p` that ends the text so far; the prefix function supplies the transitions. State `m` means the word has appeared and is forbidden. Then count paths of length `n` through the other states.

{{code: STR-05/avoid.teach.cpp region=solve}}

This costs `O(n · m · k)`. For `n` near `10^18` and small `m`, write the transitions as a matrix and raise it to the power `n`. The function was stressed against listing all strings.

### Worked example: avoid aa over two letters

States 0 and 1. From 0, `a` goes to 1 and `b` to 0. From 1, `a` completes the word and is dropped, `b` returns to 0. Starting with one way in state 0, the counts for lengths 1, 2, 3 are `(1,1)`, `(2,1)`, `(3,2)`, giving 5 strings of length 3, which are 8 in total minus `aaa`, `aab`, `baa`.

### Many patterns, many conditions

The multi-pattern automaton of the fourth suffix-array article gives one machine for a whole dictionary. To require and forbid at once, run machines side by side: the pair of states is again a state, so regular languages are closed under intersection, union and complement. Complement is only simple on a deterministic machine: swap accepting and rejecting states.

### What automata cannot do

A finite machine has no unbounded counter. It cannot check that a string of brackets is balanced to arbitrary depth, or that the number of `a` equals the number of `b`. If a problem needs that, the states must include a number that grows with the input, which is ordinary dynamic programming and no longer a fixed machine.

### From expression to machine

To support choice and grouping as in full regular expressions, build a small machine for each letter and combine them with free moves for concatenation, choice and repetition. The result has a number of states linear in the length of the expression, and the same set simulation runs it. Catastrophically slow backtracking matchers, known to stall on short adversarial inputs, are avoided this way.

### Smallest deterministic machine

Two states that accept exactly the same continuations can be merged. Repeating this gives the unique smallest deterministic machine for the language. The suffix automaton of the first section is that smallest machine for the set of all suffixes of a string, apart from the missing dead state, which is why it is so compact.

### Worked example: divisible by three

An automaton can do arithmetic too. Read a binary number from the left and keep only its remainder modulo 3. Reading a digit `b` turns the remainder `r` into `(2r + b) mod 3`. So there are three states.

For `1011`, which is 11: from 0 to 1, then with 0 to 2, with 1 to `5 mod 3 = 2`, with 1 to 2 again. And 11 leaves remainder 2. ✓

Two automata can run **side by side**. "Divisible by 3 and without two ones in a row" has 3 · 2 states, namely the pairs. Counting such numbers is then the same DP as for forbidden words. That is the whole theory behind many digit problems.

### Where the picture breaks

> [!picture] Where the inspector differs
> Fingers only mark positions.
>
> | The picture says | What to remember |
> |---|---|
> | each finger remembers its path | only the position is kept |
> | any number of fingers is fine | the word holds 64 |
> | the template can count | finite states cannot |
> | a failed guess means going back | nothing is ever retried |

### Mistakes and misconceptions

> [!watch] Forgetting that the star may be skipped at once
> For the pattern `*a` and the text `a`, position 1 must be alive before any letter is read. If the start set contains only position 0, `a` is swallowed by the star, and the match fails. After each step, **and at the start**, also switch on the position behind every star.

> [!watch] Shifting the number 1 as an `int`
> `1 << 40` is undefined for a 32-bit number; often it acts like `1 << 8`. Patterns up to 30 symbols pass all your tests, longer ones fail. Write `1ULL << i`.

> [!watch] A pattern that does not fit in the word
> A pattern of 64 symbols has the positions 0 to 64, that is 65 states. The last one, the only accepting one, falls out of a 64-bit word, so nothing ever matches. The limit is 63 symbols. Beyond it use a `bitset`.

> [!watch] Swapping accepting and other states in a nondeterministic machine
> On the same text one run may accept and another not. The machine accepts, and after the swap it accepts again through the other run. So the swap does not give "all texts that do not match". Make the machine deterministic first; then there is exactly one run.

> [!watch] Treating the star like a regex star
> In this section, `a*b` means "an `a`, then anything, then a `b`", so `axxb` fits. In a regular expression, the star repeats the letter before it: `aaab` and even `b` fit, but `axxb` does not. Read in the statement which star is meant before you draw the states.

> [!watch] Stopping when the end of the pattern is reached
> For `a*b` and the text `abc`, position 3 is alive after `ab`. But one letter is left, and the whole text must match. Look at the final position only after the last letter. For "occurs somewhere", put a star at the end instead.

> [!watch] Counting the forbidden state
> For texts without `aa`, state 2 means "`aa` has been read". If you add it to the result, you get all 4 texts of length 2 instead of 3. Never enter this state, or leave it out of the sum in every step.

### Check yourself

**1. Predict.** Does `*` match the empty text?

<details class="answer">
<summary>Closure</summary>

Yes. The star may stand for nothing, so position 1 is alive before the first letter.

</details>

**2. True or false.** Every nondeterministic machine has an equivalent deterministic one.

<details class="answer">
<summary>Subset construction</summary>

True. Its states are the sets of positions that can be alive together. There may be up to `2^m` of them.

</details>

**3. Find the bug.** On `*`, the code sets only position `i + 1` after reading a letter.

<details class="answer">
<summary>The star absorbs</summary>

The star must also stay at `i`, to swallow more letters. With only `i + 1`, it stands for exactly one letter.

</details>

**4. What changes if....** the pattern may match anywhere in the text?

<details class="answer">
<summary>Add stars</summary>

Put a star in front of the pattern and one behind it. The stars take up whatever stands before and after the match.

</details>

**5. Compute by hand.** Strings of length 2 over `ab` avoiding `aa`.

<details class="answer">
<summary>Three of four</summary>

3: ab, ba and bb. Only `aa` is excluded.

</details>

**6. Explain it back.** Why is backtracking sometimes exponential?

<details class="answer">
<summary>Repeated choices</summary>

It tries the same pair (place in the text, place in the pattern) again and again. There are only `n · m` such pairs, so remember them.

</details>

**7. Cost.** Text `10^6`, pattern 60 symbols?

<details class="answer">
<summary>Product</summary>

About `6·10^7` simple steps if you go through all positions, or `10^6` steps with one machine word.

</details>

### Worked example: two stars

Match `*a*` against `bab`. Position 0 is the first star. The closure at the start gives positions 0 and 1. Reading `b`: position 0 stays on the star, position 1 wants `a` and dies. The closure restores 1, so the set is again 0 and 1. Reading `a`: position 0 stays, position 1 advances to 2, which is the second star, and the closure adds 3, the end. Reading `b`: positions 0 and 2 stay on their stars, position 3 has nothing after it and dies, and the closure from 2 adds 3 again. The end is alive after the last letter, so the answer is yes.

Notice that position 3 died and was recreated. Being at the end part-way through the text means nothing; only the set after the final letter decides.

### Bits instead of a loop

For patterns without stars, the whole step can be one line: shift the set left by one and keep only the positions whose symbol accepts the letter, using a precomputed mask for each letter. This is the shift-and method. Stars add the positions that stay where they are, kept by a second mask. The result runs in one or two machine instructions per letter of text, which makes it attractive for short patterns over very long texts.

### Building the table once

When the same pattern is tested against many texts, turn reachable sets into numbered states as they are first met and remember the transitions. Only the sets that occur are ever built, which is usually a tiny fraction of the theoretical maximum.

### Change one thing

A class of letters such as `[abc]` must be supported. Predict. Give each pattern position a 26-bit mask of allowed letters and test the mask instead of equality.

### Variants and extensions

- **Shift-and.** Each state is one bit, and one shift and one AND move all of them. Good for patterns up to 64 letters ([[BITS-03.04]]).
- **From many states to one.** Take sets of states as new states. There can be up to `2ⁿ`, but often there are few.
- **Long strings.** Count accepted strings of length `10¹⁸` with powers of the transition matrix ([[ALG-01.03]]).
- **Several rules at once.** The state is a pair (state of A, state of B). It accepts if both accept.

### What to practise next

- Simulate `*a?b*` by hand.
- Count strings avoiding two words.
- Then take the practice pack.

### Quick recap

- State sets replace guessing.
- Closure after every letter.
- Deterministic and nondeterministic machines are equal in power.
- Counting strings is walking the machine.

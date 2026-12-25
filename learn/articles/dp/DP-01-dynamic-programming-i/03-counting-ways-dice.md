---
id: DP-01.03
title: "Counting ways"
level: L3
hard: false
prereqs: [DP-01.02]
cues: ["counting ways", "count the number of ways", "dp for counting", "modulo 10^9+7", "state remembers the last run", "no three equal in a row", "binary strings with a rule", "count strings", "split a text into dictionary words", "ways to cut a string", "dp over prefixes", "add the ways of the smaller cases", "last element and run length", "counting with a small memory of the past", "sum over the last piece", "number of valid sequences", "answer modulo a prime"]
---

> [!story] The turnstile guard
> A guard stands at a turnstile and lets people into a hall, one at a time, in two colours of wristband, red and blue. The hall has one rule: no three guests with the same colour in a row. The guard cannot remember the whole queue. He keeps a card with two facts: the colour of the last wristband, and whether the last two were the same. When the next guest comes, those two facts are all he needs: if the colour is new, the run starts again at one; if it is the same, the run grows to two; and if the run is already two and the colour is the same, he turns the guest away. A manager asks: "how many different queues of 20 guests could you have let in?" The guard cannot count them one by one, because there are over a million. But he can say, for each card, how many queues of each length lead to that card, and push those numbers forward one guest at a time.

Counting problems are the easiest place to meet dynamic programming, because the transition is always a sum: the number of ways to reach a state is the sum of the numbers of ways to reach the states one step before it. This section shows two counting problems. In the first, the state must remember a little of the past (the guard's card). In the second, the state is a position in a text and the transition tries every possible last piece.

### The picture: the guard's card

> [!picture] A card with two facts
> The guard's card is a state, and the guest is a transition.
>
> | At the turnstile | In the program |
> |---|---|
> | the card: last colour and run length | the **state** `(bit, run)` |
> | one more guest arrives | one **transition** to a state of the next length |
> | the guest has the same colour as before | `run` goes from 1 to 2 |
> | the guest has the other colour | the run restarts at 1 for the other colour |
> | a guest turned away | no arrow: the state `(bit, 3)` does not exist |
> | the number of different queues that lead to a card | the **count** stored for that state |
> | the number of all valid queues of this length | the sum of the counts over all cards |

![A diagram with four boxes: bit 0 with a run of 1, bit 0 with a run of 2, bit 1 with a run of 1, bit 1 with a run of 2. Arrows show adding the same bit going from run 1 to run 2, and adding the other bit going from any state to a run of 1 on the other bit. A note says that a run of 2 cannot grow.](img/runs.svg)

The picture shows all the states: there are only four, however long the queue is. The trace counts the valid queues of lengths 1 to 7, split by the state they end in. By the symmetry of the two colours, the two bits have the same numbers, so the table shows one of them. The last line of the trace lists all ten valid strings of length 4, to check the count by eye.

{{trace: DP-01/strings.trace.md}}

Read the rows. At length 3 there are `2 + 1 = 3` valid strings per bit that end in that bit, which is 6 in total out of 8: the two strings `000` and `111` are missing. At length 4 there are 10 out of 16. The numbers `2, 4, 6, 10, 16, 26, 42` form a sequence in which every number is the sum of the two before it: this is no accident, and the reason is in the section "Why it works".

### The idea in plain words

**Count by the last step.** To count the valid strings of length `n`, sort them by the state they end in. Each valid string of length `n` is a valid string of length `n - 1` plus one more bit. So the count for a state at length `n` is the sum of the counts at length `n - 1` over all the states from which this state can be reached.

**The state is what the rule looks at.** The rule "no three equal bits in a row" looks at the last two bits. All we need to know about the past is the last bit and whether the one before it was the same. That makes four states. If the rule were "no five equal in a row" we would need the last bit and a run length from 1 to 4, which is eight states. The rule decides the state.

**Counting uses addition; optimising uses a maximum.** In the last section the transition combined candidates with `max`. Here it combines them with `+`. Everything else about the method stays the same: say what the state means, write the transition, set the base case, fill in an order.

**The answer is large, so take it modulo a prime.** Counts grow fast (`2^n` is the limit). Problems ask for the count modulo `10^9 + 7`. Reduce after every addition, so the numbers stay below `2 · 10^9 + 14` and fit in `long long`. Subtraction needs a little care: add the modulus before taking the remainder, so that the result is never negative.

**Counting pieces of a text.** The second pattern is a text of `n` letters and a list of allowed words. A *cut* splits the text into consecutive pieces, each of which is an allowed word. The state is a prefix length `i`; the value `ways[i]` is the number of cuts of the first `i` letters. Sort the cuts of the first `i` letters by their last word: if the last word is `w` and it matches the end of the prefix, the rest of the cut is a cut of the first `i - |w|` letters. So `ways[i]` is the sum of `ways[i - |w|]` over all words `w` that end exactly at position `i`.

### A tiny example by hand

**Strings.** Take `n = 4` and follow the cards.

- Length 1: the strings `0` and `1`. For each bit there is one string with a run of 1.
- Length 2: from `0` we can add `0` (run 2) or `1` (run 1 on bit 1). So for bit 0: run 1 comes from the strings that ended in bit 1 (one string, `10`), and run 2 comes from the string `0` (`00`). The same for bit 1. In total 4 strings.
- Length 3: for bit 0, run 1 comes from all strings that end in 1 at length 2: `01` (run 1) and `11` (run 2), so 2. Run 2 comes from the strings that end in 0 with run 1: `10`, so 1. Per bit 3, in total 6. The missing strings are `000` and `111`.
- Length 4: for bit 0, run 1 gets `3` (all strings ending in bit 1 at length 3), run 2 gets `2` (the run-1 strings ending in bit 0). Per bit 5, in total 10.

**Words.** Text `abab`, words `ab`, `a`, `b`, `ba`. Set `ways[0] = 1`.
- `i = 1` (`a`): the word `a` ends here, so `ways[1] = ways[0] = 1`.
- `i = 2` (`ab`): the words `b` (from position 1) and `ab` (from position 0) end here: `ways[2] = ways[1] + ways[0] = 2`.
- `i = 3` (`aba`): the words `a` (from 2) and `ba` (from 1) end here: `ways[3] = ways[2] + ways[1] = 3`.
- `i = 4` (`abab`): the words `b` (from 3) and `ab` (from 2) end here: `ways[4] = ways[3] + ways[2] = 5`.

The five cuts are `ab|ab`, `a|b|ab`, `ab|a|b`, `a|b|a|b` and `a|ba|b`.

### The precise version

Strings with no three equal bits. The table `ways[bit][run]` is rewritten for each length.

{{code: DP-01/snippets.cpp region=count-strings}}

Cutting a text into words. Here `ways[i]` counts the cuts of the first `i` letters, and each word is tried as the last piece.

{{code: DP-01/snippets.cpp region=count-cuts}}

Rules to remember:

1. **Count by the last step.** Group the objects by how they end, and the transition becomes a sum over the groups.
2. **The state is exactly what the rule looks at.** If the next move depends on the last two items, remember the last two items (or a summary of them, such as a run length).
3. **Each object must be counted once.** The groups must not overlap, or the sum counts some objects twice. The state "last bit and run" classifies each string in exactly one way.
4. **Set the base case to the empty object.** There is exactly one empty prefix, so `ways[0] = 1`. This is what lets a word that covers the whole prefix contribute 1.
5. **Reduce modulo the prime after every addition.** Subtraction: add the modulus first.
6. **Give the rule a proof by small cases.** Compare with a brute-force count for lengths up to 10 before trusting the table.

### Why it works

**In one breath.** Every valid object of size `n` has a last step, removing it leaves a valid object of size `n - 1` in a state from which that step is allowed, and every such pair gives back a valid object, so the counts add up with no gaps and no double counting.

**The full argument.** We prove it for the strings; the argument for the words is the same.

Let `W(n, b, r)` be the number of valid strings of length `n` that end with bit `b` and have a last run of exactly `r` equal bits (`r = 1` or `2`). We claim:

- `W(n, b, 1) = W(n-1, 1-b, 1) + W(n-1, 1-b, 2)`;
- `W(n, b, 2) = W(n-1, b, 1)`;

for `n >= 2`, with `W(1, b, 1) = 1` and `W(1, b, 2) = 0`.

*First line.* Take a valid string that ends in bit `b` with a run of exactly one. Remove the last bit. The string that remains is valid (removing a bit cannot create a run of three), has length `n - 1`, and ends in the other bit `1 - b`, with a run of 1 or 2. Conversely, from any valid string of length `n - 1` that ends in `1 - b`, appending `b` gives a valid string that ends in `b` with a run of exactly one. These two maps are inverses of each other, so the counts are equal.

*Second line.* Take a valid string that ends in `b` with a run of exactly two. Remove the last bit. The remaining string ends in `b` with a run of exactly one (the run was `bb` and is now `b`). Conversely, appending `b` to a valid string that ends in `b` with a run of one gives a valid string with a run of two. Again the maps are inverses.

*No more cases.* A run of three would be a violation, so the only possible runs are 1 and 2. A string of length `n` falls in exactly one of the four classes, so the total is the sum of the four numbers.

*Why the totals follow the sum-of-two rule.* By symmetry the two bits have equal counts. Write `x_n = W(n, b, 1)` and `y_n = W(n, b, 2)` for either bit. Then `x_n = x_{n-1} + y_{n-1}` and `y_n = x_{n-1}`, so `x_n = x_{n-1} + x_{n-2}`. That is the rule seen in the table.

*Cuts of a text.* Let `C(i)` be the number of cuts of the first `i` letters. Group the cuts by their last word `w`. The word `w` is the last piece exactly when the prefix ends with `w`, and the rest is a cut of the first `i - |w|` letters. Different words give different groups (they are different last pieces), and for a fixed word the cuts of the rest are all different. So `C(i)` is the sum of `C(i - |w|)` over the words that match.

**Check on the tiny example.** The strings case gave `W` values with totals `2, 4, 6, 10` for lengths 1 to 4. The brute-force listing at the bottom of the trace has 10 strings of length 4. The words case gave `1, 1, 2, 3, 5`, and the five cuts were listed one by one.

### What it costs

The strings table has 4 states per length, so the work is `O(n)` with a constant of about 8 additions; the memory is `O(1)`, because only the previous length is needed. The word-cut table has `n + 1` cells, and each tries every word: `O(n · L)` where `L` is the total length of the words (each comparison costs the word's length). Memory is `O(n)`.

How fast does the count grow? The run below shows the number of valid strings and the share of all `2^n` strings that is valid.

{{code: DP-01/counts.run.md}}

At `n = 60`, only about 4 strings in a million are valid, yet there are still `5 · 10^12` of them. The count grows by a factor of about 1.6 per step, a rate that is exponential but much slower than the `2^n` of all strings. We cannot list them, but we can count them in 60 steps.

### Example problem E1: no three equal bits

> **Problem.** Count the binary strings of length `n` in which no three neighbouring bits are equal. Print the count modulo `10^9 + 7`.
>
> Limits: `1 <= n <= 10^6`.
>
> Sample input: `4`. Sample output: `10`.

In the sample, the 16 strings of length 4 lose the six that contain `000` or `111`: `0000`, `0001`, `1000`, `1111`, `1110`, `0111`. The remaining ten are `0010`, `0011`, `0100`, `0101`, `0110`, `1001`, `1010`, `1011`, `1100`, `1101`.

**Plan.**
1. **State.** `ways[bit][run]`, with `run` equal to 1 or 2.
2. **Transition.** The lines of the proof above, taken modulo `10^9 + 7`.
3. **Base.** Length 1: one string for each bit, run 1. **Answer.** The sum of all four cells at length `n`.

{{code: DP-01/bits3.teach.cpp region=solve}}

The program was compared with a slow one that lists all `2^n` strings and checks each for three equal bits in a row. The random inputs are the lengths 1 to 16. The hand-made inputs are the lengths 1, 2, 3, 4, 5, 6, 10, 16 and 20, which include the shortest length with a missing string (3) and a length for which the brute force still finishes quickly (20, about a million strings).

**Cost.** `O(n)` time and `O(1)` memory.

**Contest version.** Use the symmetry of the two bits: keep only the number of strings ending in a run of one and in a run of two (both bits together).

{{code: DP-01/bits3.contest.cpp region=snippet}}

### Example problem E2: cutting a text into words

> **Problem.** You are given a text of lowercase letters and a list of distinct words. Count the ways to cut the whole text into consecutive pieces, each of which is a word of the list. Two cuts are different if they cut the text at different places or use different words. Print the count modulo `10^9 + 7`.
>
> Limits: the text has at most `5000` letters; the list has at most `100` words, each at most `100` letters.
>
> Sample input: `abab`, then `4`, then the words `ab`, `a`, `b`, `ba`. Sample output: `5`.

The five cuts of the sample are listed in the example above.

**Plan.**
1. **State.** `ways[i]` is the number of cuts of the first `i` letters.
2. **Transition.** For every word that matches the text directly before position `i`, add `ways[i - |w|]`.
3. **Base.** `ways[0] = 1`. **Answer.** `ways[n]`.

{{code: DP-01/splitwords.teach.cpp region=solve}}

When no cut exists the answer is 0, as for the text `a` with the list `b`.

The program was compared with a slow one that recurses on the text without any memory: it tries every word at the start of what is left and counts the cuts of the remainder. The random inputs have an alphabet of two or three letters, one to five distinct words of one to four letters, and a text of up to 14 letters, built from the words (three times in five) or drawn at random. The hand-made inputs include the sample, one word that matches the one-letter text, one word that does not, `aaaa` with the words `a` and `aa`, `abc` with the words `a`, `bc` and `ab`, twelve letters `a` with three words, `abcabc` with `abc` and `ab`, `bb`, `abba` with a word that is the whole text, and `baab`.

**Cost.** For each of the `n` positions, each word costs one comparison of up to its length: `O(n · L)` where `L` is the total length of the words, at most `5000 · 10 000 = 5 · 10^7` character comparisons. Memory `O(n)`.

**Contest version.** The same two loops.

{{code: DP-01/splitwords.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the guard's card is not enough
> The guard is a good picture of a state that remembers a little. It breaks in three places.
>
> | The guard says | What the program must also handle |
> |---|---|
> | the card has a fixed number of cases | for other rules the number of cases can grow with the input (for example the length of the current run), and the state count must still fit in memory and time |
> | the guard counts whole queues | the program counts them modulo a prime, so the true count is not visible; testing needs a brute force that also reduces modulo the prime |
> | the queue is one sequence | for the text problem the pieces have different lengths, so a transition jumps back by a different amount for each word |
> | only valid queues enter the hall | some rules are easier to count by taking all objects and removing the bad ones; that works only if the bad ones are also easy to count |

### Mistakes and misconceptions

> [!watch] Counting some strings twice
> If two different states can contain the same string, summing over the states double-counts it. Make the states a partition: every string must be in exactly one.

> [!watch] A base case of 0
> For counting the empty object counts as one way. With `ways[0] = 0` every cell stays 0.

> [!watch] Forgetting the modulus in one place
> If one addition is not reduced, the next multiplication or sum can overflow `long long` for large `n`. Reduce every time, or the answers are wrong from some `n` on.

> [!watch] A negative remainder
> Modulo 7, the difference `3 − 5` should be 5. In C++, `(3 - 5) % 7` gives −2, because `%` keeps the sign. The table goes on with a negative number, and in the end a negative "number of ways" is printed. Write `(a - b + 7) % 7`, with your own modulus.

> [!watch] Mixing up "ends with" and "contains"
> The state records how the prefix ends, which is what the next step depends on. It does not need to record what the prefix contains.

> [!watch] Counting cuts of a text with duplicate words in the list
> If the same word appears twice in the list, it is counted twice and the answer is too large. Remove duplicates first, unless the statement says the copies are different words.

> [!watch] Counting sums without their order
> For the total 3 with dice, 1+2 and 2+1 are two different sequences of throws. Together with 3 and 1+1+1 there are 4 ways. If you count sets, you get 3. Read whether the statement counts sequences or collections. The two need different loops ([[DP-01.05]]).

### Check yourself

**1. Four cards.** List the four states of the turnstile problem and say which of them can be followed by a guest of the same colour.

<details class="answer">
<summary>Show answer</summary>

The states are (0, run 1), (0, run 2), (1, run 1) and (1, run 2). Only the two states with run 1 can be followed by the same colour, and the result is the run-2 state of that bit.

</details>

**2. Hand run.** How many valid strings of length 5 and 6 are there?

<details class="answer">
<summary>Show answer</summary>

16 and 26. Each total is the sum of the two before it: `6 + 10 = 16` and `10 + 16 = 26`.

</details>

**3. A new rule.** Count the binary strings with no two neighbouring ones. Which states do you need?

<details class="answer">
<summary>Show answer</summary>

Only the last bit: two states. After a 1 the next bit must be 0. The counts again grow by the sum-of-two rule.

</details>

**4. The base case.** In the text problem, why is `ways[0] = 1`, and what is the answer for the text `a` with the list `a`?

<details class="answer">
<summary>Show answer</summary>

The empty prefix has exactly one cut, the one with no pieces, and a word that covers a whole prefix adds exactly that one. For the text `a` with the word `a`, `ways[1] = ways[0] = 1`.

</details>

**5. Cost of the cut table.** With a text of 5000 letters and 100 words of 100 letters each, how many character comparisons does the table do at most?

<details class="answer">
<summary>Show answer</summary>

At most `5000 · 100 · 100 = 5 · 10^7`. Each of the 5000 positions tries 100 words, and each comparison looks at up to 100 letters. That is fast.

</details>

**6. Spot the bug.** A student writes `ways[i] += ways[i - len]` without the check `len <= i`. What happens?

<details class="answer">
<summary>Show answer</summary>

For a word longer than the prefix, `i - len` is negative, so the program reads before the start of the array (undefined behaviour). The check `len <= i` must come first.

</details>

### Variants and extensions

- **Longer rules.** "No `k` equal bits in a row" needs `2(k-1)` states: a bit and a run length below `k`. The transition is the same shape.
- **More letters.** With `c` colours instead of two, the "other colour" transition has `c - 1` choices, which multiplies the switch term. The last section of this article does this for a fence ([[DP-01.09]]).
- **Forbidden pattern.** A rule such as "no substring 010" needs the last two bits as the state. For longer patterns a state that tracks the matched prefix of the pattern is used, which is a small finite automaton.
- **Counting with a total.** "Count the strings with exactly `k` ones" adds `k` to the state: `ways[i][ones][...]`.
- **Counting pieces with different costs.** The next two sections change the sum into a minimum or add an order to the pieces ([[DP-01.04]], [[DP-01.05]]).

### What to practise next

- Go on to [[DP-01.04]], where the same table finds a minimum cost instead of a count.
- Count by hand the valid strings of length 5 with no `11`, and compare with the table method.
- Write the word-cut table for the text `aaaaa` with the words `a`, `aa`, `aaa`, and check that the answer is 13.

### Quick recap

- A counting transition is a sum over the ways a state can be reached, grouped by the last step.
- The state holds exactly what the rule needs from the past: here the last bit and its run length.
- The states must partition the objects, or the sum counts some objects twice.
- The empty object counts as one way, so the base case is 1, not 0.
- Counts are taken modulo a prime after every addition; subtractions add the modulus first.
- For text pieces, `ways[i]` sums `ways[i - |w|]` over the words that end at position `i`.

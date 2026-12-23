---
id: ADH-04.04
title: "Constructions on strings and permutations"
level: L3
hard: false
prereqs: [ADH-04.03]
cues: ["constructions on strings and permutations", "construct the answer", "lexicographically smallest", "smallest permutation with a property", "no fixed point", "number in its own place", "binary string with separated ones", "repeating block and a tail", "build it greedily", "greedy with a feasibility check", "print -1 if impossible", "n mod 2 cases", "last three elements special", "first different position decides", "pattern from brute force output"]
---

> [!story] The ribbon printer
> A print shop decorates ribbons with a stamp. The stamp makes a little pattern, and the printer presses it again and again along the ribbon, edge to edge. Usually the ribbon length is not a multiple of the stamp length, and the last piece must be handled with care: sometimes it is a shorter stamp, sometimes a slightly different one so that the pattern still closes properly. A customer orders a ribbon with a strange rule ("no two red beads together, and the ribbon must read alphabetically first among all that obey"). The printer does not try all ribbons. She asks which stamp, repeated, is the smallest, and what to do at the end so that the rule is still kept.

Many constructive problems ask you to *print* an object: a permutation, a string, a grid. Often the statement adds "the smallest in lexicographic order" so that the answer is unique and the checker can compare text. This section shows how to build such answers. The shape is almost always the same: a *repeating block* for most of the answer and a small *fix-up at the end* that depends on the remainder of the length. We find the blocks by reasoning about the first position where an answer could be smaller, and we check the result against a brute force on small inputs.

### The picture: a stamp and a tail

> [!picture] A repeating stamp along a ribbon
> Press the stamp along the ribbon. When the ribbon runs out, the tail needs a special piece.
>
> | At the print shop | In the problem |
> |---|---|
> | the ribbon of fixed length | the output of length `n` |
> | the stamp | the repeating block (for example, a swapped pair `i+1, i`) |
> | the number of full stamps | `n` divided by the block length |
> | the leftover at the end | `n` modulo the block length; the tail |
> | the special last piece | the fix-up that keeps the rule true at the end |
> | the rule "no two red beads together" | the constraint the whole answer must obey |
> | "alphabetically first" | the lexicographic order: the first position where two answers differ decides |
> | a ribbon so short that no pattern fits | the case where the answer is `-1` |

![Two strips of boxes. The top strip shows the permutation two, one, four, three, six, five, eight, nine, seven built from three swapped pairs and a rotation of the last three. The bottom strip shows the bit string zero zero zero zero one zero one zero one built from four free zeros and a tail of one, zero, one, zero, one.](img/tail.svg)

The trace shows the smallest permutation with no number in its own place for `n` from 2 to 9. Look at the pattern: for even `n` the answer is swapped pairs; for odd `n` it is swapped pairs with a rotation of three at the end.

{{trace: ADH-04/derange.trace.md}}

The second trace builds the smallest binary string with three non-adjacent ones for `n = 9`, step by step: first the free zeros, then the repeated block `1 0`, then the last `1`.

{{trace: ADH-04/sparse.trace.md}}

### The idea in plain words

**Lexicographic order, in one sentence.** Compare two answers from the left; the first position where they differ decides, and the one with the smaller value there is smaller. So to make an answer small, make its *first* positions small, even at the cost of the later ones.

**Greedy with a feasibility check.** Build the answer position by position. At each position try the candidates in increasing order and take the first one for which the rest *can still be completed* to a valid answer. The hard part is the check. For many problems the check is a simple counting condition: "there must be room for the remaining ones" or "at least two numbers must remain".

**Let a brute force show the shape.** For small `n` list the true smallest answers (this is Section 03 again). Look for a repeating block and for the rule that governs the end. Then prove the pattern by the greedy argument above.

**The answer often has three parts.** A *prefix* of free choices, filled with the smallest values; a *block* repeated several times; a *tail* of fixed shape. The sizes of these parts depend on `n` and on `n` modulo the block length.

**When there is no answer.** Print `-1` (or whatever the statement says) when the feasibility check fails at the very start. Do this before building anything.

### A tiny example by hand

**Smallest permutation with no number in its own place.** `n = 5`. Position 1 cannot hold 1, so the smallest choice is 2. Position 2 cannot hold 2; the smallest unused number is 1, and 1 is allowed there. Positions 3, 4 and 5 remain with the numbers 3, 4, 5. If position 3 takes 4 and position 4 takes 3, position 5 would be left with 5: its own place, not allowed. So the pair swap `4 3` does not work. The next choice for position 4 is 5, which leaves 3 for position 5. The answer is `2 1 4 5 3`. For `n = 4` the pair swap works: `2 1 4 3`.

**Smallest binary string with separated ones.** `n = 9`, `k = 3`. Three ones with no two touching need at least five places (`1 0 1 0 1`). So the string can start with `9 - 5 = 4` zeros free. A smaller string would need a `0` where ours has its first `1`, and then three ones would have to fit in four places, which needs five. So the answer is `0000` followed by `10101`: `000010101`.

### The precise version

**Permutation, no number in its own place.**
1. If `n = 1`, print `-1`: the only permutation has `1` in place 1.
2. Starting from position `i = 1`, while at least four positions remain, or exactly two, put `i+1` then `i` and move on by two.
3. If three positions remain (this happens exactly when `n` is odd and at least 3), put `i+1, i+2, i`.

{{code: ADH-04/snippets.cpp region=smallest-derangement}}

**Binary string with** `k` **separated ones.**
1. If `k = 0`, print `n` zeros.
2. If `2k - 1 > n`, print `-1`.
3. Otherwise print `n - (2k - 1)` zeros, then `k - 1` copies of `10`, then `1`.

{{code: ADH-04/snippets.cpp region=separated-ones}}

Rules to remember:

1. **Decide impossibility first.** Find the condition under which no answer exists and test it before building.
2. **Look at the first position where an answer could be smaller.** That position tells you what the best answer must do.
3. **Fill the prefix with the smallest values** that still allow a completion.
4. **Repeat a block**, then add a tail that depends on the remainder.
5. **Check against a brute force** that lists all valid answers in order and takes the first; the output must be identical.
6. **Print with care.** `n` up to `2 * 10^5` means up to that many numbers on one line; use fast output.

### Why it works

**In one breath.** Lexicographic order lets you decide the answer left to right: at each position take the smallest value that still leaves a completable rest, and the repeating block appears because the same decision repeats at every second position.

**The full argument for the permutation.** Call a permutation *good* if no number stands in its own place. For `n = 1` no good permutation exists. Now assume `n >= 2` and build the smallest one position by position. Any good permutation completes from any state in which the remaining positions are exactly the remaining numbers shifted together and at least two of them remain (rotate the remaining numbers by one place). So the only failure to avoid is leaving exactly one number for the last position, since it would sit in its own place.

*Position `i`, with at least two numbers left and the prefix being swapped pairs so far.* The smallest candidate would be `i` itself (the smallest number left), but it is not allowed. The next is `i + 1`. Taking it leaves at least one number for the rest, so we continue. *Position `i + 1`.* The smallest number left is now `i`, and it is allowed because `i != i + 1`. Taking it gives the pair `i + 1, i`. This is possible when after it either nothing is left (so `n` was even) or at least two numbers are left. If exactly one number is left after the pair, that number is the last position's own number, which is forbidden. So with exactly three positions `i, i+1, i+2` left, the pair swap fails. Then position `i + 1` cannot take `i` (it would force `i + 2` into its own place). The next smallest is `i + 2`, and the last position gets `i`. That gives the rotation `i + 1, i + 2, i`. By induction, swapped pairs with a final rotation of three for odd `n` is the smallest good permutation.

**The full argument for the string.** The characters are `0` and `1` with `0 < 1`. Let `f = n - 2k + 2` be the position of the first `1` in our string (for `k >= 1`). Everything before position `f` is zero. A valid string that is smaller than ours would agree with it up to some position and then have `0` where ours has `1`. The first `1` of ours is at `f`, and before `f` ours has zeros only, so the smaller string would have zeros in positions `1..f`. Its `k` ones would then have to lie in the last `n - f = 2k - 2` places, but `k` separated ones need `2k - 1`. So no valid string is smaller. Our string is valid: `k` ones, each pair separated by a zero. So it is the smallest.

**Check on the tiny examples.** The brute force program lists all permutations in dictionary order and prints the first one with no number in its own place; it agrees with the construction for every `n` from 1 to 9 in the stress tests. The same holds for all strings of length up to 14 against the string construction.

### What it costs

Building the answer takes `O(n)` time and `O(n)` memory (the output itself is that long). The brute force takes `n!` or `2^n` steps, which is why it is only used for tiny `n`.

The run shows how fast the brute-force search grows: for each `n` it counts how many permutations the search looks at before it reaches the answer, in dictionary order.

{{code: ADH-04/derange.run.md}}

The answer sits near the front of the list because the smallest numbers come first, but the number of permutations the search must look at grows quickly: for `n = 10` it is over 368 thousand. The construction needs ten steps.

For the output, build the permutation in a vector and print it with a single `printf` per number or with a string buffer. For the binary string, build a `std::string` and print it once.

### Example problem E1: smallest permutation with no fixed place

> **Problem.** Given `n`, print the lexicographically smallest permutation `p` of `1..n` in which `p_i != i` for every `i`. If no such permutation exists, print `-1`.
>
> Limits: `1 <= n <= 2 * 10^5`.
>
> Sample input: `5`. Sample output: `2 1 4 5 3`.

**Plan.**
1. **Impossible case.** Only `n = 1`.
2. **Build.** Swapped pairs, and for an odd `n` a rotation of the last three.

{{code: ADH-04/derange.teach.cpp region=solve}}

The loop condition `n - i + 1 >= 4 || n - i + 1 == 2` says "at least four positions remain, or exactly two". When three remain, the loop stops and the rotation is added. For `n = 3` the loop does not run at all, and the rotation gives `2 3 1`.

The program was compared with a slow one that runs through all permutations in dictionary order and prints the first without a number in its own place (`n` from 1 to 9). The hand-made inputs are every `n` from 1 to 9.

**Cost.** `O(n)` time.

**Contest version.**

{{code: ADH-04/derange.contest.cpp region=snippet}}

### Example problem E2: smallest string with separated ones

> **Problem.** Given `n` and `k`, print the lexicographically smallest string of `n` characters `0` and `1` that has exactly `k` ones, no two of them next to each other. If there is none, print `-1`.
>
> Limits: `1 <= n <= 2 * 10^5`, `0 <= k <= n`.
>
> Sample input: `9 3`. Sample output: `000010101`.

**Plan.**
1. **No answer** when `k >= 1` and `2k - 1 > n`.
2. **Build.** `n - (2k - 1)` zeros, then `k - 1` copies of `10`, then `1`.

{{code: ADH-04/sparse.teach.cpp region=solve}}

The program was compared with a slow one that tries all `2^n` strings in dictionary order for `n` up to 14. The hand-made inputs include `1 0`, `1 1`, `1 2`, `2 1`, `2 2`, `3 2`, `3 3`, `5 2`, `5 3`, `6 3`, `7 4`, `8 0`, `14 7` and `14 8`.

**Cost.** `O(n)` time.

**Contest version.**

{{code: ADH-04/sparse.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the stamp stops helping
> The stamp and tail are a good model of structured answers. They miss several things.
>
> | The printer says | What to remember |
> |---|---|
> | the stamp repeats forever | many answers have a different shape at the *start* as well (a prefix of free zeros above); the repeating part is only in the middle |
> | the tail depends on the leftover | for some problems the leftover has more than two cases (for blocks of three, three tails); work out each leftover from small cases |
> | the pattern fits the whole ribbon | when the rule links far-apart positions (for example, "exactly `k` pairs of a kind"), the construction needs a counting argument and not only a repeating stamp |
> | a shorter ribbon means a shorter stamp | for the smallest answer the *front* is the part you fix first; shortening the ribbon can change the beginning too |

### Mistakes and misconceptions

> [!watch] Forgetting the impossible case
> `n = 1` for the permutation and `2k - 1 > n` for the string have no answer. Without the early check the program prints a wrong string or reads outside an array.

> [!watch] Forgetting `k = 0`
> Zero ones is a valid request and the answer is all zeros. The formula `n - (2k - 1)` gives `n + 1`, which is wrong. Handle `k = 0` first.

> [!watch] Taking the greedy choice without the feasibility check
> Taking the smallest allowed number at each step gives `2 1 4 3 5` for `n = 5`, which puts 5 in its own place. The check for the last positions is the whole point.

> [!watch] Confusing smallest with any valid
> If the statement asks for the lexicographically smallest, an answer that merely obeys the rule is wrong, even when a checker accepts only valid outputs on the samples.

> [!watch] Comparing numbers as text
> In a permutation the order is by the *numbers*, not by their digits. `10` is larger than `9`. The construction works on numbers, so this only matters if you compare answers as strings in a test.

> [!watch] Slow output
> For `n = 2 * 10^5`, printing with a call per character through a slow stream can be too slow. Build one string and print it once, or turn off the synchronisation of `cin`/`cout` with the C streams.

> [!watch] Deciding feasibility too late
> For the smallest permutation without fixed places, you fill the places greedily and look at the end whether the last one works. With 5 left for place 5 you must go back over many steps. Ask at **each** step whether the rest can still be completed. Here only the last two or three places are critical.

### Check yourself

**1. Hand run.** What is the smallest permutation with no number in its own place for `n = 7`?

<details class="answer">
<summary>Show answer</summary>

Swapped pairs `2 1 4 3`, then the three positions 5, 6, 7 are rotated: `6 7 5`. The answer is `2 1 4 3 6 7 5`.

</details>

**2. Why not swap the last pair?** For `n = 5` why is `2 1 4 3 5` not allowed?

<details class="answer">
<summary>Show answer</summary>

Position 5 would hold the number 5, its own place. A permutation with no number in its own place must leave at least two numbers for the last positions, so the three last positions need a rotation instead.

</details>

**3. The string.** What is the smallest string for `n = 6`, `k = 3`?

<details class="answer">
<summary>Show answer</summary>

Three ones need five places, so one zero is free: `0` then `10`, `10`, `1`, giving `010101`.

</details>

**4. Impossible.** For which `k` is there no answer when `n = 6`?

<details class="answer">
<summary>Show answer</summary>

`2k - 1 > 6` means `k >= 4`. So `k = 4, 5, 6` give `-1`. For `k = 3` the answer is `010101`.

</details>

**5. Larger string.** If the statement asked for the lexicographically *largest* string with the same rule, what would you build for `n = 9`, `k = 3`?

<details class="answer">
<summary>Show answer</summary>

Put the ones as far left as possible: `101010000`, that is `10` repeated `k - 1` times, then `1`, then the leftover zeros. Largest means the first position holds a `1` and the zeros go to the end.

</details>

**6. Spot the bug.** A student builds the string as `(10)` repeated `k` times and then zeros. For `n = 9`, `k = 3` this gives `101010000`. Why is it wrong for the smallest string?

<details class="answer">
<summary>Show answer</summary>

It is a valid string but not the smallest: it starts with a `1`, while a string starting with zeros is smaller. It is the *largest* valid string, the answer to the opposite question. (It also overflows when `n = 2k - 1`, where the last `0` of the last copy does not fit.)

</details>

### Variants and extensions

- **Largest instead of smallest.** Fill the prefix with the largest values; for the string, the ones go to the left, as in check 5.
- **A second rule.** If zeros must also be separated or if runs have a maximum length, the stamp changes (for example `1 0 0` repeated) and so does the tail. Work from a brute force table.
- **The** `k`**-th answer.** If the statement asks for the `k`-th smallest in order, use the same greedy with counting: at each position count how many completions each candidate leaves and skip whole groups; see [[CMB-01]].
- **Permutations with other properties.** Exactly `k` fixed places, or "neighbours differ by at least 2": the brute force shows the first pattern, and the tail is often more irregular. See the examples of [[ADH-03]].
- **Constructions on grids.** The same stamp idea works in two dimensions: fill a pattern and repair the border (the magic square of odd size is a famous case, built by a fixed walking rule).

### What to practise next

- Go on to [[ADH-04.05]] to connect constructions with proofs of optimality.
- Write the brute force for "smallest permutation where neighbours differ by at least 2" and print the answer for `n = 4..9`. Look for the block.
- Change the string problem to "no two ones adjacent and no two zeros adjacent" and find the unique answer.

### Quick recap

- Lexicographic smallest: fix the first positions to the smallest values that still allow a completion.
- Most answers are a free prefix, a repeating block and a tail that depends on `n` modulo the block length.
- Decide impossibility first, from a counting condition.
- Prove the shape by asking what a smaller answer would have to do at the first position where it differs.
- Check the construction against a brute force that lists all valid answers in order.
- Handle the special values (`n = 1`, `k = 0`) explicitly.

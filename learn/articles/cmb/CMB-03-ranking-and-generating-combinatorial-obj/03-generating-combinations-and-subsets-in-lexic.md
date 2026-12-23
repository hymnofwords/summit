---
id: CMB-03.03
title: "Generating combinations and subsets in lexicographic order"
level: L4
hard: false
prereqs: [CMB-03.02]
cues: ["generating combinations and subsets in lexicographic order"]
---

> [!story]
> A science club has six volunteers and needs a team of three. It wants to list every possible team exactly once in increasing alphabetical order so that the team sheets can be checked. Selecting Alice, Ben and Chen is the same team as Chen, Ben and Alice. Enumerating arrangements would repeat each team six times.
> How can you visit the teams directly, keeping only the current team in memory?

### The picture

> [!picture] Three seats with numbered tokens
> Think of a row of seats holding increasing numbered tokens. Each seat must have a token larger than the seat to its left. Try to increase the rightmost token that still leaves enough larger tokens for all later seats. After increasing it, fill the later seats with the smallest available consecutive tokens.
>
> | In the situation | In the method |
> |---|---|
> | tokens numbered 1 through n | available distinct items |
> | k seats | size of combination |
> | rightmost movable token | rightmost position below its maximum |
> | refilling later seats | smallest feasible suffix |

![From combination 1,4,5 among five items, the next combination is 2,3,4; increasing the first position and resetting the suffix.](img/03.svg)

### The idea in plain words

Represent a combination of k elements by its k increasing labels. To get the next combination in lexicographic order, change the latest possible position. Increase that label by one, then make the suffix the smallest legal one. When no position can increase, the final combination has been reached.

Subsets are combinations of varying sizes. A list of increasing elements and a binary mask both describe a subset, but their natural lexicographic orders are different. Decide what representation the problem requires.

### A tiny example by hand

For n=5 and k=3, begin with 1,2,3. The final combination is 3,4,5. There are ten combinations.

| Step | Current | Rightmost change | Next |
|---|---|---|---|
| 0 | 1,2,3 | last position | 1,2,4 |
| 1 | 1,2,4 | last position | 1,2,5 |
| 2 | 1,2,5 | middle position | 1,3,4 |
| 3 | 1,3,4 | last position | 1,3,5 |
| 4 | 1,3,5 | middle position | 1,4,5 |
| 5 | 1,4,5 | first position | 2,3,4 |
| 6 | 2,3,4 | last position | 2,3,5 |
| 7 | 2,3,5 | middle position | 2,4,5 |
| 8 | 2,4,5 | first position | 3,4,5 |

> [!pause] Why does 1,4,5 jump to 2,3,4?
> Check which of its positions can increase while leaving space for the rest.

The last value already equals five. The middle value can be at most four because one larger value must follow it. Only the first value can increase. Once it becomes two, the smallest valid suffix is three, four.

### The precise version

Let c be a strictly increasing vector of k labels in the range 1 through n. Use zero-based array indices for its positions. At index i there are k-i-1 positions still to fill. Since each needs a larger label, the current label cannot exceed n-(k-i-1), which equals n-k+i+1.

Scan backwards from i=k-1 to zero. If c[i] is strictly below its upper bound, increment it. Set each later c[j] to c[j-1]+1. Return true to indicate that a successor was produced. If no position can move, return false without changing the combination.

{{code: CMB-03/generation.hpp region=successor}}

Initialise c with 1,2,...,k. Print it once, then repeat while the function returns true. The do-while form is useful because k=0 still has one combination, the empty vector. In that case the backwards loop starts at -1 and runs zero times, returning false. Be careful if you use an unsigned loop index. Subtracting one from zero would wrap around.

### Why it works

Any combination that follows the current one in lexicographic order must share some prefix and then have a strictly larger value at the first differing position. A successor should keep the shared prefix as long as possible. If a later index can legally increase, changing an earlier index would skip a combination that still shares that earlier prefix.

Therefore the first differing index must be the rightmost index with room to increase. At that index, increasing by one is the smallest possible change. Every larger new value would skip the arrangement with the one-step increase. Once the prefix ending at that new value is fixed, the smallest legal suffix is the consecutive increasing sequence. This produces the least combination that is strictly greater than the current one.

The upper bound ensures that the suffix exists. If c[i]<n-k+i+1, then c[i]+1 <= n-k+i+1. Increasing each following position by one leads to a final value at most n. All chosen labels remain distinct and in the permitted range.

If there is no movable index, every position equals its upper bound. The current combination is the final tuple n-k+1,...,n. Starting at the smallest tuple and repeatedly producing the exact lexicographic successor therefore visits every combination once and stops.

This proof also gives a counting identity. There are C(n,k)=n!/(k!(n-k)!) such tuples, using the usual factorial interpretation. For n=5,k=3, this is ten, matching the trace. Avoid computing the individual factorials in a narrow integer type for large n; the final combination count might fit even if the denominator and numerator do not.

### What it costs

A call can examine k positions and rewrite up to k elements, taking O(k) time in the worst case. Printing the tuple also costs O(k). Generating all combinations therefore costs O(k C(n,k)) time including explicit output and uses O(k) working storage. No algorithm can avoid the output size when every tuple must be printed in full.

The output count can become enormous. C(40,20) is 137,846,528,820. Even a constant-time successor would not make printing all these combinations practical. Long before implementing enumeration, calculate the count that the problem could request. If a task only asks for the number of valid combinations, use counting rather than outputting them.

For tasks with a bit mask representation, a simple enumeration of all 2^n masks visits every subset. Filtering on popcount equal to k wastes masks if k is near zero or n. The direct combination generator avoids that waste. If you only need subsets that satisfy additional constraints, backtracking can prune prefixes. The useful representation depends on what must be produced or counted.

### Tested input and output driver

{{code: CMB-03/task03.cpp}}

### Example problem E1: Choosing every inspection team

A warehouse has seven inspectors, numbered 1 through 7. It wants every two-person team on a sheet, ordered first by the smaller label and then by the larger. Begin with 1,2. Move the second label through 3,4,5,6,7. At 1,7, the second label is at its maximum, so move the first label to 2 and reset the second to 3.

For each possible first value i, there are 7-i choices for the second. The counts are 6,5,4,3,2,1, adding to 21 teams. This agrees with C(7,2)=21. The generator uses two stored labels. If the warehouse later asks only for the number of teams, this counting argument is enough.

One detail matters if the team size becomes zero. There is one possible choice of no inspectors, and it may represent an intentionally empty shift. A loop that prints only after successfully advancing would miss the first combination, including that empty case. Initialise and emit before advancing.

### Example problem E2: Jumping to a combination

Suppose the warehouse instead requests the eighth combination of three inspectors among five, counted from one. We can generate the first seven successors, or count blocks and jump to it.

The zero-based rank is seven. Prefix 1 leaves two places to be filled from four larger values, so gives C(4,2)=6 combinations. Skip those six. Prefix 2 leaves two places from 3,4,5, giving C(3,2)=3. The residual rank one lies in this block, so select 2.

For the second label, trying 3 leaves one place chosen from 4 or 5, giving two completions. Residual rank one belongs to this block. Select 3. The remaining options are 4 and 5. Rank one selects 5. The answer is 2,3,5, agreeing with row seven of the earlier zero-based enumeration.

This is the combination version of unranking. At each possible label x with t further places, the block size is C(n-x,t). Count earlier blocks to rank, or subtract them to unrank. Calculate binomial coefficients with Pascal's recurrence C(n,k)=C(n-1,k-1)+C(n-1,k), and cap at one more than the maximum queried rank if exact larger counts are unnecessary.

The colexicographic order gives another convenient formula for combinations. It compares the largest differing entry first. For increasing zero-based labels a0,...,a(k-1), colex rank is the sum of C(a_i,i+1). To see the largest-label term, count all k-element combinations whose largest label is less than a(k-1). There are C(a(k-1),k). Repeat on the remaining k-1 entries. This formula is for colex order. It does not give lexicographic rank unless the chosen ordering happens to match.

### Where the picture breaks

The tokens suggest that a single seat changes each time. The lexicographic successor may reset an entire suffix. If your objective depends on the cost of inserting or removing one element, this reset might be expensive. Minimal-change ordering is a different tool, covered in [[CMB-03.04]].

### Mistakes and misconceptions

> [!watch] Producing the same set in several orders
> 1,2 and 2,1 are the same combination. If each place runs over all unused values, you print every set `k!` times: for `k = 3`, six times. Demand rising values, so that each set has exactly one form.

> [!watch] Using n as every position's maximum
> You choose 3 of 5 items. If the first position may grow to 5, there is nothing left for the other two, and the program prints lists such as `5 6 7`. The first can be at most 3, the second at most 4. Position `i`, counted from 0, ends at `n − k + i + 1`.

> [!watch] Incrementing without resetting the suffix
> From 1,4,5, increasing 1 to 2 leaves 2,4,5 and skips 2,3,4.

> [!watch] Forgetting the first combination
> The loop `while (next(c)) print(c);` moves on before it prints. `1,2,3` is missing, and you see 9 lines instead of 10. Print the current one first and then ask for the next: `do … while`.

> [!watch] Counting down with an unsigned type
> For `k = 0` the search from the right starts at `k - 1`. In `size_t` that is 18446744073709551615, not -1. And the test `i >= 0` is always true. Use a signed `int` for the position.

> [!watch] Assuming lex and mask order agree
> Choose 2 of 4 items. As lists, the order is 12, 13, 14, 23, 24, 34. As masks, with item 1 at the lowest bit, `23` is 6 and `14` is 9, so 23 comes **before** 14. For 2 of 3 items both orders agree, and the mistake stays hidden. Read which order the statement wants.

> [!watch] Overlooking output size
> C(40,20) exceeds one hundred billion. Even a tiny operation per combination cannot make full output practical.

### Check yourself

How many empty combinations exist?

<details class="answer">
<summary>One empty choice</summary>

Exactly one: taking nothing. That is why `C(n, 0) = 1`.

</details>

What follows 1,3,5 for n=5,k=3?

<details class="answer">
<summary>Move the middle</summary>

`1,4,5`. The 5 cannot grow, so the 3 becomes 4, and the smallest possible value follows.

</details>

What is the largest value at index one for n=8,k=4?

<details class="answer">
<summary>Leave two slots</summary>

6. Two more, larger values must follow it, and these can only be 7 and 8.

</details>

Why use the rightmost movable position?

<details class="answer">
<summary>Longest common prefix</summary>

Changing earlier would skip a valid later change with the same prefix.

</details>

What is the final combination of size two from six items?

<details class="answer">
<summary>Use the largest labels</summary>

`5,6`, the two largest items. No position can grow any more.

</details>

How many suffix choices after choosing first label 2 for n=6,k=3?

<details class="answer">
<summary>Choose two greater labels</summary>

`C(4,2) = 6`: two of the four values 3, 4, 5 and 6.

</details>

### Change one thing

Change the five-label example from k=3 to k=2. At 1,5 the second label is full. Increment the first to two and reset the second to three. The next combination is 2,3. The total count is C(5,2)=10.

### Variants and extensions

Increasing tuples are useful for fixed-size choices. Subset masks are convenient when every item is independently in or out. For enumeration where the cost lies in updating the current subset's score, consider binary reflected Gray code. Some fixed-size combination Gray orders swap one selected item with one unselected item; this is a different generation contract.

### Verified program outputs

Here is what the finished program printed on some small cases. The input column shows the values in the order the program reads them.

{{trace: CMB-03/03.trace.md}}

### Quick recap

Generate exactly the next increasing tuple by moving the rightmost possible value and filling its suffix minimally. To jump by rank, count blocks of completions with binomial coefficients.

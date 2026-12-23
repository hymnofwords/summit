## The 60-second version

**Most classic DP problems are one idea: keep a table over "how much of the input I have used", and fill each cell from a few smaller cells.** Which smaller cells, and how big the table is, is what changes.

- **0/1 knapsack.** `best[c]` is the best value for capacity `c`. Add one item at a time, and run `c` *downwards* so each item is used once. Upwards gives the unbounded knapsack. If the capacity is huge and the values are small, index the table by value and minimise the weight ([[DP-02.01]]).
- **Subset sums.** One bit per total: `reach |= reach << w`. To count, keep a number per total or per remainder, and use a copy of the row. When a rule is about neighbours, put the last value in the state ([[DP-02.02]]).
- **Two strings.** `len[i][j]` for the first `i` and `j` letters: tie equal last letters, or drop one letter (LCS); delete, insert or keep-or-replace (edit distance). Walk back from the corner to print the answer ([[DP-02.03]]).
- **Increasing subsequence.** Keep the smallest possible ending for each length; one binary search per number gives `O(n log n)`. Strict increase uses `lower_bound`, non-decreasing `upper_bound`; the fewest piles equals the longest non-decreasing run ([[DP-02.03]]).
- **Weighted intervals.** Sort by end, take or skip, and find the compatible prefix by binary search with `start - gap`. Greedy by earliest finish fails with profits ([[DP-02.04]]).
- **State design.** Add to the state whatever the next step must know: the last bit, how many equal pairs so far ([[DP-02.04]]).
- **Probability and games.** Push probability forward one step at a time; doors keep their mass; fractions use a modular inverse. A game position wins if some move reaches a losing one ([[DP-02.05]]).
- **Speed-ups.** A window sum is a difference of prefix sums. Top-down with a map visits only the states it needs ([[DP-02.06]]).
- **Debugging.** Compare with a brute force on tiny inputs, print both tables, find the first differing cell. Two rows give an alignment score; divide and conquer recovers the path in linear memory ([[DP-02.07]]).
- **Different results.** The catalogue of subsequences doubles with each letter; subtract the last batch for the same letter. Pairs (length, count) give the number of longest climbs ([[DP-02.08]]).

## Use this when

**You choose items, intervals or letters, and a total, a count or an order limits you** ([[DP-02.01]], [[DP-02.04]]).

**The question is about two words or two sequences: how similar, how many edits, what they share** ([[DP-02.03]]).

**A problem asks for a longest rising run, or the fewest piles or chains** ([[DP-02.03]]).

**You need a count modulo a prime, with a remainder or a last value that matters** ([[DP-02.02]]).

**A DP is right but too slow because each cell adds up a window, or because the state space is huge and sparse** ([[DP-02.06]]).

**Your DP gives a wrong answer and you cannot see why** ([[DP-02.07]]).

**You must count different subsequences, count the longest increasing ones, or find a shortest text that contains two words** ([[DP-02.08]]).

**Not this article:**
- States, transitions and the basic counting and minimum tables: [[DP-01]].
- DP over ranges `[l, r]`, bitmasks and digits: the later DP articles.
- Speeding a DP with data structures, hulls or monotone choices: later articles.
- Games with several pieces that need Grundy values: the game articles.

## When you're stuck on a problem like this

Walk down these questions in order. Stop at the first one that gives you something to do.

1. **What am I choosing, and what limits me?** Name the items and the limit ([[DP-02.01]]).
2. **What does the table remember?** Write one sentence: "`dp[i][j]` is the best/number of ... using the first `i` ... with `j` ..." ([[DP-01.09]]).
3. **Which smaller cells make this cell?** For items: with or without the last one. For two strings: the last letters. For intervals: the compatible prefix ([[DP-02.03]], [[DP-02.04]]).
4. **Which loop direction?** If an item may be used once, the table is read before it is changed ([[DP-02.01]]).
5. **Which index is small?** Weight, value, remainder, last value. Index by the small one ([[DP-02.01]], [[DP-02.02]]).
6. **Is the table too big or the transition too slow?** Two rows for the length, divide and conquer for the path, prefix sums for a window, a map for a sparse space ([[DP-02.06]], [[DP-02.07]]).
7. **Is "best" the right question?** Greedy fails with weights; count instead if the problem asks for ways ([[DP-02.04]]).
8. **Does a game or a probability fit?** Winning means some move reaches a losing position; probabilities add over disjoint events ([[DP-02.05]]).
9. **Does the answer match a brute force on tiny inputs?** If not, print both tables ([[DP-02.07]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| 0/1 knapsack | `for item: for (c = C; c >= w; --c) best[c] = max(best[c], best[c - w] + v);` |
| Unbounded knapsack | the same with `for (c = w; c <= C; ++c)` |
| Reachable sums | `reach \|= reach << w;` on a `bitset` |
| Count by remainder | copy the row; `next[(r + x) % m] += ways[r]` |
| Last value in the state | `next[v] = sum of ways[u]` over allowed `u` |
| LCS | `a[i-1] == b[j-1] ? len[i-1][j-1] + 1 : max(len[i-1][j], len[i][j-1])` |
| Edit distance | `min(d[i-1][j] + 1, d[i][j-1] + 1, d[i-1][j-1] + (a[i-1] != b[j-1]))`, base row and column `0, 1, 2, ...` |
| LIS length | `lower_bound` in `tails`, append or replace; `upper_bound` for non-decreasing |
| Weighted intervals | sort by end; `best[i] = max(best[i-1], best[upper_bound(start - gap)] + profit)` |
| Window sum | `prefix[i] - prefix[max(0, i - k)]`, then `+ MOD` before `% MOD` |
| Fraction mod prime | `a * power(b, MOD - 2) % MOD` |
| Game | `win[i] = some move reaches a losing square` |

**Numbers to remember.** A table `n * C` with `n = 100` and `C = 10^5` is `10^7` cells: fine. Two strings of 5 000 letters is `2.5 * 10^7` cells. The LIS on 200 000 numbers needs about `1.8 * 10^6` comparisons with the list and `2 * 10^10` with the double loop. A chain of `10^6` recursive calls overflows the call stack.

**The three most common bugs.** Running the capacity loop in the wrong direction. Forgetting the base row and column of a string table. Subtracting prefix sums modulo a prime without adding the modulus.

### Practice assignment · Four problems

These four tasks read their input from standard input and print the answer. They practise a bitset of reachable sums (01), recognising a string problem in disguise (02), sorting then an increasing subsequence (03), and a count with a prefix-sum window (04). Task 01 is open; tasks 02 to 04 are folded, one fold each.

**Run your code locally.** Open `learn/work/DP-02/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Just enough

A shop sells `n` bars of chocolate (`1 ≤ n ≤ 100`) and bar `i` weighs `a_i` grams (`1 ≤ a_i ≤ 1000`). You want at least `T` grams (`1 ≤ T ≤ 10^5`) and you buy each bar at most once. Print the smallest total weight of a set of bars that is at least `T`, or `-1` if even all the bars are not enough.

The first line holds `n` and `T`. The second line holds `a_1 ... a_n`.

**Sample input**

```input
5 12
4 9 5 7 3

```

**Sample output**

```output
12
```

<details class="spoiler">
<summary>Hint for 01</summary>

Which totals can be made? Keep one bit for every total from 0 to 100 000, and when a bar of weight `x` arrives, shift the whole row up by `x` and merge it with the old row. The shift must use the row from *before* the bar, so that a bar is used once. At the end, look for the first lit bit at position `T` or above. A `bitset` of 100 001 bits does the shift in one operation. Test `T` larger than the sum of all the bars.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — One bar of 5 grams and a target of 7: not enough

```input
1 7
5

```

```output
-1
```

**Test 2** — Bars 2, 3, 4 and a target of 1: the smallest bar is enough

```input
3 1
2 3 4

```

```output
2
```

**Test 3** — Four bars of 3 grams and a target of 10: you must buy all four

```input
4 10
3 3 3 3

```

```output
12
```

**Test 4** — Bars of 10, 20 and 30 grams and a target of 100: not enough

```input
3 100
10 20 30

```

```output
-1
```

**Test 5** — A big input: 100 bars of 400 to 1000 grams and a target of 50,001

```input
100 50001
918 864 746 971 944 793 890 417 563 552 861 401 724 695 766 626 712 535 477 616 926 705 993 972 584 738 589 793 639 859 651 858 418 970 843 757 698 757 680 999 756 500 567 463 837 714 672 585 629 873 502 631 593 517 588 705 790 437 419 800 948 577 536 524 790 798 646 436 996 758 415 635 779 864 830 713 498 828 435 836 600 499 427 939 883 594 761 694 988 981 419 881 927 798 919 742 592 680 813 659

```

```output
50001
```

</details>

<details class="spoiler">
<summary>Task 02 · Mirror word</summary>

#### 02 · Mirror word

A word has `n` lowercase letters (`1 ≤ n ≤ 3000`). A *subsequence* keeps letters in their order but may skip some. Print the length of the longest subsequence of the word that reads the same forwards and backwards.

The only line holds the word.

**Sample input**

```input
character

```

**Sample output**

```output
5
```

<details class="spoiler">
<summary>Hint for 02</summary>

A subsequence that reads the same both ways is a subsequence of the word that is also a subsequence of the word written backwards. So the answer is the length of the longest common subsequence of the word and its reverse. Fill the table of prefixes with two rows. Do not confuse this with the longest palindromic *substring*, which must be contiguous: `abcba` and `abxcba` behave differently.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A single letter

```input
a

```

```output
1
```

**Test 2** — Three different letters

```input
abc

```

```output
1
```

**Test 3** — Four equal letters

```input
aaaa

```

```output
4
```

**Test 4** — Fifteen letters, a palindrome itself

```input
abacabadabacaba

```

```output
15
```

**Test 5** — A big input: 2,500 random letters over three letters

```input
abcbaacbaabbcaabcaabacbbbabaaabcbacbccbbbbcbcbabbacabaaabacaccbabccbabbcaccacbbaacbcbcbabacbbbbbcacccccbbaccaabbcbaabcbcacbbcaabbcacbaaacaccbcbbcacbabbcbbaacacacbbccaccaababcbbbcbbabaaaabaaabcacaccbbaaababcccabbacaaccccbbaaaabcbaaaabbabaacbbbcccaaababcabcbababbabbacaabbbccaaaccabbccccbbaaaababbcaacccbcaaabacbbcbbabbccbcacbabbaabbcbbbaaccbbbbcaacbaccbbbbaacbaccaabacccbccaccacccaaacccaaacbabcbcaaababcbcbbcabacccabbaaabcaccccccaaaaacacacaccbbaccbccbbbcabbcccbacbacbcbacacaccccacbbaccbccbcbaaccbccacbbacccbcabacbaacaccbaacbabababaacbccbcbacbcbbbababbbcbcbaacaacbcbbbababbcbbaabbbabbcacbcababacacbabbbcacbacbbbcbabbaacabbbcaabcaaabcbaccaaaacbabbbaacacabaabbcacccabaaacaacccacccbbabcbaccbbbaccabaabacabcacbacbbbacaabbaaaacbbbccccabcbbccbcccbccbcabbcacccbcabcccababcacbaacbcbbaabbabcbbbaccbbcccacbababbcbabaabaccccaaacccbaabbccccbaccaccbaabbcacaabcaabbccbccbcacbaabcbbbbbbbbabbcbcccbcbcacccaacbaacbcabccbacbcaaccabbcabbacbbabaaaaaaaccbabababacacaacabbccababbcccbabbcbbccbcccabbbcbcaaabaccbcccabcbacbcaabcaacbabbccbbaaacbacbccbaccacabccaacabbcbbcbacaacaabaabababccababbabcbacbabcaabbbacabacccaccbbbcabbacabaaccbcabbbbaccacbaaccbaaccbbbcbacbbabbbbbabababbccabcbccbccabaababcbaaacbcaabbbabbbacbcaabcaccacaaabababaaaccacaccabacbabbbacacaabcbacbbcbacaacabcacacaabbcabbbccbccacabbcbbcabccbababbaacabbbabccabcbbbccccbcccbaabbbbbcbcbaacaacabbbacbbbcaaccabbbccabcbcacacbbbccbabcacbcabbbccaabbacbbbacaaaccacbbabababbccbcaaabcbcaababaacbabcaacaabbbccabcbabcaccababbbbbcabbccccbcabaaaccabcababbbccbbacaacbaacaabaacbaacbacbccacbcccaccabcaaaabacaacbabcacaabbbbabaabbabcbbbbabbbbacaababcabbaacaccbccabbcbcbaabbcbaacbcaaabcbccacbbbabaacacacaacbbabaaacacacaacaaacacacbcbbccaaaccbbcbcbaccbbbbbccabacacbaacaababcbcacbacbccabbcccaccbbaccbabbbabbacbccaabccaaabbbbacaaabbaaccaccbabcbbbcacbbcbbaababbcbbcbacacaababcaaccbcabcbbbabbcbaaaaacbcaacaacbcaaaaabacbcabccbbbccbacbcbbcabccaacbccbbaccbccccccbbbbbacbbbbacaacccabcabbcaaaabbbaaacbaacaccbcccaabbcacccbabacaaaccabaaaaccabbacccbbcabbabbccabbcbbbcccacaabccccabcbababcaacacbaababacccbbabbaaccaccaabbbbccabbbbbcbbaacaaabbaabaaaaabaaaaccbbccbbaacccaaacabcbbcaacacccbccbaaccbbcaccaaacaccaaacbcbcbcbbccabbcccabaabcbabaaaacbbbbbacabbcaccabccacaccacccabaabbbcacccccbbbcaaabbbaaccabbaccaabcaaacbcacaaababaccbaabbababbcbcabbbaaabbcbcbbbccbabbbcbacbaabbbaaabccbccbcbacbcccccbbbacbabcaaaabacacbcbaacccbaaaabbccccccbbcccbbcaaacabcbbcbcbbcbbbccbcbbcabbaccbaccbbababcbbcaabbbbbccbcabcbaaccacacabbaaaccabcbcccbabcabbbbbcabbaccaabcbabcbacacbbcccaabccbbbbbbaacacacbabababacabccaaabacbaabbabccc

```

```output
1789
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Nesting boxes</summary>

#### 03 · Nesting boxes

There are `n` boxes (`1 ≤ n ≤ 2 * 10^5`). Box `i` has width `w_i` and height `h_i` (`1 ≤ w_i, h_i ≤ 10^9`). A box fits inside another box if its width *and* its height are both strictly smaller. Print the largest number of boxes that can be put one inside the next.

The first line holds `n`. Each of the next `n` lines holds `w h`.

**Sample input**

```input
6
5 4
6 4
6 7
2 3
9 9
1 1

```

**Sample output**

```output
5
```

<details class="spoiler">
<summary>Hint for 03</summary>

Sort the boxes by width. After that, a chain of boxes is a strictly increasing run of heights, and the problem becomes a longest increasing subsequence, which you can do in `O(n log n)` with the list of smallest endings. One trap: boxes with the *same* width cannot nest. If two such boxes were in increasing order of height, the run would use both. Order boxes of equal width by height from large to small, so that a strictly increasing run can pick at most one of them.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A single box

```input
1
3 3

```

```output
1
```

**Test 2** — Three boxes of equal width: none fits in another

```input
3
2 2
2 3
2 4

```

```output
1
```

**Test 3** — Three boxes that grow in both directions

```input
3
1 1
2 2
3 3

```

```output
3
```

**Test 4** — Boxes whose heights fall as widths grow

```input
4
1 5
2 4
3 3
4 2

```

```output
1
```

**Test 5** — Three boxes of equal height and growing width: none fits in another

```input
3
1 2
2 2
3 2

```

```output
1
```

**Test 6** — A big input: 200,000 random boxes

This case is too long to print here. The local checker runs it as test 6 of this task.

</details>

</details>

<details class="spoiler">
<summary>Task 04 · Light strings</summary>

#### 04 · Light strings

A string of lamps has `n` lamps, each on or off. For safety no `k` lamps in a row may be in the same state (`1 ≤ n ≤ 10^6`, `2 ≤ k ≤ 10^6`). Print the number of different rows of lamps, modulo 998244353.

The only line holds `n` and `k`.

**Sample input**

```input
3 2

```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint for 04</summary>

Build the row run by run. Fix the first lamp's state, and let `s[i]` be the number of valid rows of length `i` that start with that state. The first run has length 1 to `k - 1`, and what follows is a valid row of the remaining length that starts with the *other* state. So `s[i]` is the sum of `s[i - r]` for `r = 1 .. min(k - 1, i)`, with `s[0] = 1`. That sum is a window: use a running total. The answer is `2 * s[n]`. Add the modulus before reducing a difference.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — Five lamps, no three in a row equal

```input
5 3

```

```output
16
```

**Test 2** — One lamp

```input
1 2

```

```output
2
```

**Test 3** — Four lamps, no four equal

```input
4 4

```

```output
14
```

**Test 4** — Ten lamps, no two in a row equal

```input
10 2

```

```output
2
```

**Test 5** — A big input: a million lamps and `k = 1000`

```input
1000000 1000

```

```output
315078054
```

</details>

</details>

### Where to return if you get stuck

- Task 01: reachable totals with a shifted bitset, and why the shift uses the old row, in [[DP-02.02]]; the 0/1 idea in [[DP-02.01]].
- Task 02: the table of prefixes of two words in [[DP-02.03]]. The reverse trick is the only new step.
- Task 03: the list of smallest endings and the strict or non-strict choice in [[DP-02.03]]; sorting before a DP is the idea of [[DP-02.04]].
- Task 04: a window sum by prefix sums in [[DP-02.06]]; choosing what the state means in [[DP-02.04]].
- If a program passes the samples but fails the big test, check the type of every total, the modulus on a difference, and the time of an inner loop in [[DP-02.06]].

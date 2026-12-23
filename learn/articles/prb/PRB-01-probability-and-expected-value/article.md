## The 60-second version

**Probability is counting with weights.** List outcomes that are equally likely, or draw the tree of choices, and add up the part you care about. Then use two shortcuts: split into cases, and add expectations one small piece at a time.

- **Sample space.** Outcomes first, events second. Two dice have 36 outcomes, not 11 ([[PRB-01.01]]).
- **Four steps.** Tree, event, edge chances, sum. Multiply along a path ([[PRB-01.02]]).
- **Conditioning.** `P(A given B) = P(A and B) / P(B)`; independence means the news changes nothing ([[PRB-01.03]]).
- **Total probability.** Split into disjoint cases, weigh, add. Reverse with Bayes ([[PRB-01.04]]).
- **Random variables.** A number read from the outcome; for a maximum count "at most" ([[PRB-01.05]]).
- **Linearity.** `E[X + Y] = E[X] + E[Y]`, always. Count with indicators ([[PRB-01.06]]).
- **Expected-value DP.** `E[state] = step + average of next states`, filled from the end ([[PRB-01.07]]).
- **Modulo p.** `a/b` is `a * b^(p-2)` ([[PRB-01.08]]).
- **Classics.** Distinct values by one indicator per value; maximum by tail sums ([[PRB-01.09]]).

## Use this when

**The statement says "probability", "random", "uniformly" or "expected"** ([[PRB-01.01]]).

**A process happens in steps and each step is a choice** ([[PRB-01.02]], [[PRB-01.07]]).

**You are told something has happened and asked about the rest** ([[PRB-01.03]], [[PRB-01.04]]).

**A total over all permutations, subsets or arrangements is asked** and the pieces can be counted one at a time ([[PRB-01.06]]).

**The output is** `P * Q^-1` **modulo a prime** ([[PRB-01.08]]).

**Not this article:**
- Variance, tail bounds and continuous distributions: the second probability article.
- Randomised algorithms such as random pivots: the randomised techniques article.
- Games with random moves and choices, Grundy values: the game articles.
- Markov chains with cycles solved by elimination: mentioned only.

## When you're stuck on a problem like this

Walk down these questions in order. Stop at the first one that gives you something to do.

1. **What are the equally likely things?** Write one outcome out in full ([[PRB-01.01]]).
2. **Is the opposite event easier?** "At least one" usually is one minus "none" ([[PRB-01.01]]).
3. **Can you draw the first two levels of the tree?** Look for repeated situations to merge ([[PRB-01.02]]).
4. **Is there a condition?** Count only outcomes that satisfy it ([[PRB-01.03]]).
5. **Would knowing one fact make it easy?** Split on that fact ([[PRB-01.04]]).
6. **Is it an expectation of a count?** Write it as a sum of indicators ([[PRB-01.06]]).
7. **Is it an expectation of a maximum or minimum?** Add tail probabilities ([[PRB-01.09]]).
8. **Is it "until something happens"?** State, recurrence, self-loop on the left ([[PRB-01.07]]).
9. **Does a brute force on tiny inputs agree?** Enumerate everything and compare.

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Complement | `1 - P(none)` |
| Union of two | `P(A) + P(B) - P(A and B)` |
| Condition | `count(A and B) / count(B)` |
| Posterior | `share_j * rate_j / sum of share_i * rate_i` |
| Exactly max `v` of `k` dice | `v^k - (v-1)^k` out of `m^k` |
| Expected count | sum over places of the chance at that place |
| Expected steps | `E[s] = 1 + average of E[next]` |
| Self-loop `q` | `E = (1 + rest) / (1 - q)` |
| Fraction mod p | `a * power(b, p - 2) % p` |
| Expected distinct | `m * (1 - (1 - 1/m)^n)` |
| Expected maximum | `sum over t of P(max >= t)` |

**Numbers to remember.** A repeated birthday among 23 people is slightly more likely than not. Collecting all `n` kinds takes about `n ln n` draws. A fixed point of a random permutation: expected exactly 1. `(1 - 1/n)^n` tends to `0.37`.

**The three most common bugs.** Treating unequal outcomes as equally likely. Swapping `P(A given B)` with `P(B given A)`. Dividing integers before the fraction is complete.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded, one fold each.

**Run your code locally.** Open `learn/work/PRB-01/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · All different

`n` people each pick one of `m` values, uniformly and independently (`1 ≤ n ≤ 1000`, `1 ≤ m ≤ 10^9`, and the reduced denominator fits in 64 bits). Print the chance that all picks differ as `p/q`.

The only line holds `n m`.

**Sample input**

```input
3 6

```

**Sample output**

```output
5/9
```

<details class="spoiler">
<summary>Hint for 01</summary>

Multiply the chances that each new pick avoids the earlier ones: `m/m`, `(m-1)/m`, and so on. Reduce before multiplying. If `n > m` two picks must agree.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — Two people, two values

```input
2 2

```

```output
1/2
```

**Test 2** — More people than values

```input
5 3

```

```output
0/1
```

**Test 3** — One person

```input
1 1000000000

```

```output
1/1
```

**Test 4** — A week of birthdays

```input
7 365

```

```output
446324498972352/472919457153125
```

**Test 5** — A large range

```input
6 1000

```

```output
24627119381847/25000000000000
```

**Test 6** — As many people as values

```input
15 15

```

```output
14350336/4805419921875
```

</details>

<details class="spoiler">
<summary>Task 02 · Red in a circle</summary>

#### 02 · Red in a circle

An urn holds `r` red and `b` blue balls (`1 ≤ r`, `0 ≤ b`, `r + b ≤ 60`). `k` players (`2 ≤ k ≤ 60`) draw in turn without replacement, player 1 first, and the first red ball wins. Print the chance that player `j` wins, as `p/q`.

The only line holds `r b k j`.

**Sample input**

```input
2 3 3 1

```

**Sample output**

```output
1/2
```

<details class="spoiler">
<summary>Hint for 02</summary>

Choose the positions of the red balls. Player `j` wins when the first red position, counted from 0, leaves remainder `j - 1` on division by `k`.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — The second player

```input
2 3 3 2

```

```output
3/10
```

**Test 2** — Four players

```input
1 5 4 4

```

```output
1/6
```

**Test 3** — No blue balls

```input
3 0 2 2

```

```output
0/1
```

**Test 4** — A large urn

```input
30 30 2 1

```

```output
39347716854838235/59132290782430712
```

**Test 5** — One red ball among many

```input
1 59 5 3

```

```output
1/5
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Which bag</summary>

#### 03 · Which bag

There are `k` bags (`1 ≤ k ≤ 1000`), bag `i` holding `red_i` red balls out of `total_i` (`1 ≤ red_i ≤ total_i ≤ 100`). One bag is chosen uniformly, then `t` balls are drawn with replacement (`0 ≤ t ≤ 10^18`), and all are red. Print the chance the chosen bag was `j`, modulo 1000000007. The inputs keep every needed inverse defined.

The first line holds `k j t`, then `k` lines `red total`.

**Sample input**

```input
2 1 2
1 2
3 4

```

**Sample output**

```output
615384620
```

<details class="spoiler">
<summary>Hint for 03</summary>

All bags have the same starting share, so it cancels. Each bag's weight is `(red/total)^t`. The posterior is one weight over the sum.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — One bag

```input
1 1 5
2 7

```

```output
1
```

**Test 2** — No draws

```input
3 2 0
1 9
1 3
5 5

```

```output
333333336
```

**Test 3** — Equal bags

```input
3 3 10
1 2
1 2
1 2

```

```output
333333336
```

**Test 4** — Huge number of draws

```input
2 2 1000000000000
99 100
100 100

```

```output
149142690
```

**Test 5** — Four bags

```input
4 1 3
1 10
2 10
3 10
4 10

```

```output
570000004
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · Expected runs</summary>

#### 04 · Expected runs

The letters of a word of lowercase letters (length up to `10^6`) are shuffled uniformly. A run is a longest block of equal neighbouring letters. Print the expected number of runs as `p/q`.

The only line holds the word.

**Sample input**

```input
aabb

```

**Sample output**

```output
3/1
```

<details class="spoiler">
<summary>Hint for 04</summary>

The number of runs is the number of letters minus the number of neighbouring places that match. Use the expected number of matches.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — Two different letters

```input
ab

```

```output
2/1
```

**Test 2** — One letter

```input
z

```

```output
1/1
```

**Test 3** — All equal

```input
aaaaa

```

```output
1/1
```

**Test 4** — A mixed word

```input
abcabcab

```

```output
25/4
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · Finish the album</summary>

#### 05 · Finish the album

An album has `n` stickers and you already own `k` different ones (`0 ≤ k ≤ n`, `1 ≤ n ≤ 10^6`). Each packet holds one sticker, uniform over all `n`. Print the expected number of packets until the album is full, modulo 1000000007.

The only line holds `n k`.

**Sample input**

```input
6 0

```

**Sample output**

```output
900000021
```

<details class="spoiler">
<summary>Hint for 05</summary>

With `have` stickers owned, a packet is new with chance `(n - have)/n`, so the wait is `n/(n - have)`. Add these waits; you need the inverses of `1..n-k`.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — One sticker missing

```input
6 5

```

```output
6
```

**Test 2** — Already full

```input
6 6

```

```output
0
```

**Test 3** — An album of one

```input
1 0

```

```output
1
```

**Test 4** — Part way there

```input
10 3

```

```output
928571461
```

**Test 5** — A large album

```input
1000000 0

```

```output
269826812
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · Best of mixed dice</summary>

#### 06 · Best of mixed dice

You roll `k` dice (`1 ≤ k ≤ 200`), die `i` having faces `1..m_i` (`1 ≤ m_i ≤ 10000`). Print the expected largest value, modulo 1000000007.

The first line holds `k`, the second the `m_i`.

**Sample input**

```input
2
6 6

```

**Sample output**

```output
472222230
```

<details class="spoiler">
<summary>Hint for 06</summary>

Add the tail probabilities: `E[max] = sum over v >= 0 of (1 - P(max <= v))`. Die `i` is at most `v` with chance `min(v, m_i)/m_i`, and the dice are independent.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — Two different sizes

```input
2
4 6

```

```output
916666677
```

**Test 2** — A one-sided die

```input
1
1

```

```output
1
```

**Test 3** — Two tiny dice and one large

```input
3
1 1 9

```

```output
5
```

**Test 4** — Three equal dice

```input
3
10 10 10

```

```output
575000012
```

**Test 5** — Five mixed dice

```input
5
3 8 2 9 5

```

```output
415277787
```

</details>

</details>

### Where to return if you get stuck

- Task 01: multiplying along a path in [[PRB-01.02]].
- Task 02: the urn tree in [[PRB-01.02]].
- Task 03: Bayes in [[PRB-01.04]] and residues in [[PRB-01.08]].
- Task 04: indicators in [[PRB-01.06]].
- Task 05: the coupon collector in [[PRB-01.07]].
- Task 06: tail sums in [[PRB-01.09]].
- If a program passes the sample but fails a large case, check overflow and the size of your loop.

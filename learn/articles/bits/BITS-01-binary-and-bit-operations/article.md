## The 60-second version

A number is a row of bits, and a few operators work on all the bits at once. That one idea gives you tiny sets, instant parity, constant-time xor tricks and loops over every subset. Eight small facts cover almost everything, and each has one trap that costs most wrong answers.

- **Binary** ([[BITS-01.01]]). Bit `i` is worth `2^i`, counting from zero on the right. An unsigned `w`-bit value ranges from `0` to `2^w − 1`. A positive `n` needs `⌊log₂ n⌋ + 1` bits. Write zero as `0`.
- **Two's complement** ([[BITS-01.02]]). The top bit is worth `−2^(w−1)`. Minus one is all ones. Negation flips the bits and adds one, but the smallest signed value has no positive counterpart in its type. In C++20, right shift of a negative integer rounds down.
- **The six operators** ([[BITS-01.03]]). `&` both, `|` either or both, `^` different, `~` flip, `<<` and `>>` shift. For unsigned 64-bit `x` and `0 ≤ k < 64`, `x & ((1ULL << k) - 1)` keeps the lowest `k` bits. Write `(x & 1) == 0` with parentheses.
- **One bit at a time** ([[BITS-01.04]]). Test `(x >> i) & 1`, set `x | m`, clear `x & ~m`, toggle `x ^ m`, where `m = 1ULL << i`. A bit array keeps flag `i` in word `i >> 6` at bit `i & 63`.
- **Xor facts** ([[BITS-01.05]]). `x ^ x = 0` and `x ^ 0 = x`. If exactly one value occurs an odd number of times, it survives the cancellations. For two such values, split by a bit where their xor is 1. The xor from `0` through `n` has four cases, chosen by `n % 4`.
- **Prefix xor** ([[BITS-01.06]]). Start with `P[0] = 0` and set `P[i + 1] = P[i] ^ a[i]`. Query `[l, r)` with `P[r] ^ P[l]`. For an **inclusive** update `[l, r]`, toggle `D[l]` and `D[r + 1]` by `x`, then take a running xor. Leave room for `D[n]`.
- **Masks as subsets** ([[BITS-01.07]]). Bit `i` says whether item `i` is in. `|` union, `&` intersection, `a & ~b` difference, `(a & ~b) == 0` subset. Loop `mask` from 0 to `2^n − 1` for every subset, good up to `n` about 20.
- **Parity** ([[BITS-01.08]]). Parity is the xor of all bits. Fold with `x ^= x >> 32`, then 16, 8, 4, 2, 1, and read bit 0, or call `__builtin_parityll`.

## Use this when

**You are on Ladder days 152 to 157.** These days are the bits block. Use the four tasks below on day 157, and for each one write down which fact it needs before you code.

**A statement stores many yes-or-no values, or says "set", "clear", "flip" or "test" a position.** Think of one bit per value in a word, or a bit array ([[BITS-01.04]]).

**A statement says "every value appears twice except one" or "even number of times".** Xor everything ([[BITS-01.05]]).

**A statement asks for the xor of many stretches, or applies xor to many stretches.** Prefix xor or the xor difference array ([[BITS-01.06]]).

**A statement has** `n ≤ 20` **and asks about combinations of items.** Make each combination a mask and loop over all of them ([[BITS-01.07]]).

**A statement asks whether an odd or even number of something happened.** Keep one xor bit instead of a count ([[BITS-01.08]]).

**Not this article:**
- Counting the ones in a number, the lowest set bit, and loops over submasks: [[BITS-02]].
- Larger bit-based searches and tables over masks: later bitmask topics in the ladder.
- Trying every subset by recursion when you need pruning: [[SRC-01.04]].
- Range sums with many queries: [[DS-02]].

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first one that explains the failure.

1. **Is every mask wide enough?** `1 << 40` on an `int` is undefined. Write `1ULL << i` ([[BITS-01.01]]).
2. **Did you put parentheses round every bitwise test?** `x & 1 == 0` is `x & (1 == 0)` ([[BITS-01.03]]).
3. **Is the data unsigned when you shift?** A negative `int` shifts right with the sign bit copied ([[BITS-01.02]]).
4. **Did you number the bits from the right, starting at 0?** Bit `i` is worth `2^i`.
5. **Is the set operation the right one?** Difference is `a & ~b`, and complement is `full ^ s`, not `~s` ([[BITS-01.07]]).
6. **Does the xor trick match the counts?** It needs every other value to appear an even number of times ([[BITS-01.05]]).
7. **Are the range ends consistent?** With half-open ranges use `P[r] ^ P[l]`, and give `D` one extra cell ([[BITS-01.06]]).
8. **Is the loop over masks small enough?** `2^n` masks times the work per mask must fit in about `10^8` ([[BITS-01.07]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| bit `i` of `x` | `(x >> i) & 1` |
| set, clear, toggle bit `i` | `x \|= 1ULL << i;` `x &= ~(1ULL << i);` `x ^= 1ULL << i;` |
| low `k` bits | `(1ULL << k) - 1` |
| `x mod 2^k` | `x & ((1ULL << k) - 1)` |
| read or write a field | `(x >> lo) & mask`, or clear the hole and OR in `v << lo` |
| negate | `~x + 1` |
| xor of all values | `for (v : a) x ^= v;` |
| lowest differing bit | `all & (0 - all)` with an unsigned `all` |
| xor of `0 … n` | `n`, `1`, `n + 1`, `0` for `n % 4` equal to 0, 1, 2, 3 |
| prefix xor | `P[i + 1] = P[i] ^ a[i]` |
| Apply xor to `[l, r]` inclusive | `D[l] ^= x; D[r + 1] ^= x;` with `n + 1` slots |
| every subset | `for (mask = 0; mask < (1u << n); ++mask)` |
| subset test | `(a & ~b) == 0` |
| parity | `__builtin_parityll(x)` |

**Sizes to remember.** `10^3` needs 10 bits, `10^6` needs 20, `10^9` needs 30, `10^18` needs 60. `2^20` is about a million, `2^25` about 33 million. A bit array of `n` flags uses `(n + 63) / 64` words.

**The three most common mistakes.** Using `int` shifts where `1ULL` is needed. Missing parentheses around `&` tests. Reading a half-open range as a closed one in prefix xor.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise single-bit edits with parity (01), the xor facts (02), a xor difference array with prefix xor (03), and masks over a small set of people (04). Plan about an hour and a half for all four. Before you write code, say in a comment which fact you use and why it is fast enough.

**Run your code locally.** Open `learn/work/BITS-01/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Switch panel

A panel has 64 switches, numbered 0 to 63, all off at the start. Read `q` (`1 ≤ q ≤ 2 · 10^5`), then `q` commands. The command `1 i` switches switch `i` on, `2 i` switches it off, `3 i` flips it, and `4 i` asks for its state: print `1` if it is on and `0` if it is off. The command `5` (with no number) asks for the parity of the number of switches that are on: print `1` if the number is odd and `0` if it is even. Every `4` and `5` command prints one line, in order. After the last command, print one more line with the panel read as a number in which switch `i` is worth `2^i`.

**Sample input**

```input
7
1 3
1 40
4 3
5
3 3
4 3
4 40
```

**Sample output**

```output
1
0
0
1
1099511627776
```

<details class="spoiler">
<summary>Hint for 01</summary>

Keep the whole panel in one `unsigned long long` ([[BITS-01.04]]). Use the mask `1ULL << i`: `|` switches on, `& ~` switches off, `^` flips, and `(panel >> i) & 1` reads. For the parity of the number of switches on, take the parity of the whole word ([[BITS-01.08]]), for example with `__builtin_parityll`. The last line is the word itself, printed as an unsigned number (`%llu`). In the sample, switches 3 and 40 go on, switch 3 reads 1, the parity of two lit switches is 0, switch 3 flips off and reads 0, switch 40 reads 1, and the panel is `2^40 = 1099511627776`.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — Only a parity question

```input
1
5
```

```output
0
0
```

**Test 2** — The top switch

```input
2
1 63
4 63
```

```output
1
9223372036854775808
```

**Test 3** — On, then off, then a check

```input
4
3 63
3 63
5
4 63
```

```output
0
0
0
```

**Test 4** — Both ends of the panel

```input
3
1 0
1 63
5
```

```output
0
9223372036854775809
```

</details>

#### 02 · Two lonely values

Read an even number `n` (`2 ≤ n ≤ 2 · 10^5`), then `n` integers with values from 0 to `10^18`. Every value appears exactly twice, except for two different values that appear exactly once. Print those two values, the smaller first, separated by a space.

**Sample input**

```input
8
5 8 5 2 8 11 2 6
```

**Sample output**

```output
6 11
```

<details class="spoiler">
<summary>Hint for 02</summary>

Pairs cancel under xor ([[BITS-01.05]]), so the xor of all the numbers is `u ^ v` for the two lonely values. It is not zero, because `u ≠ v`, so some bit is 1 in it, and at that bit one lonely value has a 1 and the other a 0. Take the lowest such bit, `bit = all & (0 - all)`, and xor the numbers that have the bit set into one total and the rest into another. Equal values always fall into the same group, so each total ends up as one lonely value. Use `unsigned long long` for the values and print the smaller one first. In the sample, the xor of everything is `11 ^ 6 = 13`, the lowest set bit is 1, and the two groups give 11 and 6.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — Only the two lonely values

```input
2
3 5
```

```output
3 5
```

**Test 2** — A zero among them

```input
2
0 1
```

```output
0 1
```

**Test 3** — A pair of huge values

```input
4
1000000000000000000 1 1000000000000000000 2
```

```output
1 2
```

**Test 4** — The limit value and zero

```input
6
7 7 1000000000000000000 3 3 0
```

```output
0 1000000000000000000
```

</details>

#### 03 · Lamp colours

Read `n` and `m` (`1 ≤ n, m ≤ 2 · 10^5`). There are `n` lamps, numbered 1 to `n`, and each has a colour code that starts at 0. Then follow `m` updates, each `l r x` with `1 ≤ l ≤ r ≤ n` and `0 ≤ x < 2^30`: xor the code `x` onto every lamp from `l` to `r`. After all updates, print three numbers separated by spaces: the xor of all `n` final codes, their sum, and the largest code. If `m` is 0, every code stays 0.

**Sample input**

```input
6 3
1 4 5
3 6 9
2 6 4
```

**Sample output**

```output
4 48 13
```

<details class="spoiler">
<summary>Hint for 03</summary>

Doing each update with a loop costs up to `n·m = 4 · 10^10`. Use a xor difference array instead ([[BITS-01.06]]): for each update do `D[l] ^= x` and `D[r + 1] ^= x`, with `D` holding `n + 2` cells. Then walk from lamp 1 to lamp `n` with a running xor, so each lamp's final code is the running value, and fold the three answers as you go. The sum can reach `2 · 10^5 · 2^30`, so use `unsigned long long` or `long long`. In the sample, the final codes are `5 1 8 8 13 13`, with xor 4, sum 48 and maximum 13.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — No updates at all

```input
1 0
```

```output
0 0 0
```

**Test 2** — One lamp, one update

```input
1 1
1 1 5
```

```output
5 5 5
```

**Test 3** — Two equal updates cancel

```input
3 2
1 3 7
1 3 7
```

```output
0 0 0
```

**Test 4** — The widest code on part of the row

```input
4 1
2 3 1073741823
```

```output
0 2147483646 1073741823
```

</details>

#### 04 · Smallest team

Read `n` and `k` (`1 ≤ n ≤ 20`, `1 ≤ k ≤ 20`), then `n` numbers `s_i` with `0 ≤ s_i < 2^k`. Person `i` has skill `j` when bit `j` of `s_i` is 1. A team is a non-empty set of people, and it is complete when every skill from 0 to `k − 1` is held by at least one member. Print two numbers separated by a space: the size of the smallest complete team, and the number of different complete teams of that size. If no team is complete, print `-1 0`.

**Sample input**

```input
6 5
3 6 12 24 17 4
```

**Sample output**

```output
3 6
```

<details class="spoiler">
<summary>Hint for 04</summary>

With `n ≤ 20` there are at most about a million teams, so try them all as masks ([[BITS-01.07]]). Build a table `have[mask]`, the union of the skills of the people in `mask`, from the smaller mask without its lowest person: `have[mask] = have[mask & (mask - 1)] | s[__builtin_ctz(mask)]`. A team is complete when `have[mask]` equals `(1 << k) - 1`. Keep the smallest `popcount` seen so far and how many masks reach it. The table has `2^20` entries of 4 bytes, about 4 megabytes. In the sample the smallest complete team has 3 people, and there are 6 such teams.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — One person with the only skill

```input
1 1
1
```

```output
1 1
```

**Test 2** — One person with no skills

```input
1 1
0
```

```output
-1 0
```

**Test 3** — Everyone is complete alone

```input
3 2
3 3 3
```

```output
1 3
```

**Test 4** — Two skills, two copies each

```input
4 2
1 1 2 2
```

```output
2 4
```

</details>

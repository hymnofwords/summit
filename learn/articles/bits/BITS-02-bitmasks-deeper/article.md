## The 60-second version

A mask stores a set by giving each possible member one bit. **Decide whether you need one member, the number of members or all subsets.** Isolating one bit takes a few operations on a machine word. Listing the subsets of a mask with k set bits still takes at least 2^k steps if you include the empty set.

- For a nonzero unsigned word x, `x & -x` isolates its lowest set bit. For 12, binary 1100, the result is 4, binary 0100. The bit index is 2, the number of trailing zeroes ([[BITS-02.01]]).
- Starting at a positive index, `i += i & -i` increases the lowest set bit on every step. Within a limit of 10^18 this gives at most 60 visited positions. Use a type wide enough for the final jump ([[BITS-02.01]]).
- `popcount(x)` counts the ones, `parity(x)` their parity, `ctz(x)` and `clz(x)` count the zeros at the right and left ends of the word. `ctz` and `clz` of zero are undefined with the builtins, and `clz` depends on the word width ([[BITS-02.02]]).
- Use the `ll` builtins for 64-bit numbers, or the C++20 `<bit>` functions (`std::popcount`, `std::countr_zero`, `std::bit_width`), which are defined for zero ([[BITS-02.02]]).
- `popcount(a ^ b)` has the same parity as `popcount(a) + popcount(b)` ([[BITS-02.02]]).
- `x & (x - 1)` removes the lowest set bit. A positive `x` is a power of two exactly when `(x & (x - 1)) == 0`, and `while (x) { ...; x &= x - 1; }` runs once per set bit ([[BITS-02.03]]).
- A table over masks can be filled with one step per entry: `t[m] = f(t[m & (m - 1)], ctz(m))` ([[BITS-02.03]]).
- To maximise a number built from bits, decide the highest bit first: keep a bit if the pattern with it is still reachable. One high bit outweighs all lower ones together ([[BITS-02.04]]).
- A question about a limit `L` uses two states: *tight* while the prefix equals that of `L`, *free* once it has dropped below ([[BITS-02.04]]).
- The xor of `a[l..r]` is `P[r] ^ P[l-1]`. Counting subarrays with xor `K` is counting pairs of prefixes with `P[i] = P[j] ^ K`: a map of earlier prefixes, started with `P[0] = 0` ([[BITS-02.05]]).
- A sum over all subarrays splits by bit: bit `b` is set in `zeros · ones` of them ([[BITS-02.05]]).
- All subsets are `0 .. 2^n - 1`. The submasks of `m` come from `sub = (sub - 1) & m`, from `m` down to `0`. A mask and all its submasks together cost `3^n` ([[BITS-02.06]]).

## Use this when

**A statement asks for the lowest bit, or the largest power of two dividing a number**, or a Fenwick-style jump on indexes up to `10^18` ([[BITS-02.01]]).

**You need the size of a set held in a mask**, the highest or lowest element, or the number of bits needed to write a number ([[BITS-02.02]]).

**You must visit the elements of a mask**, test for a power of two, or fill a table over all masks quickly ([[BITS-02.03]]).

**The task says "the largest possible AND/OR/XOR"** or "the largest number at most `L` with a property" ([[BITS-02.04]]).

**A question is about the xor of every subarray**, a count of subarrays with a given xor, or a sum over all of them ([[BITS-02.05]]).

**Are you listing subsets or splitting each subset again?** For 20 items there are 1,048,576 masks, but over three billion mask-and-submask pairs including empty submasks ([[BITS-02.06]]).

**Not this article:**
- Binary representation, two's complement and the basic operators: [[BITS-01]].
- Further bit tricks and constructive bit problems: [[BITS-03]].
- Prefix sums and range queries in general: [[DS-05]].
- Counting with factorials and binomial coefficients: [[CMB-01]].

## When you're stuck on a problem like this

Walk down these seven checks in order. Stop at the first line that exposes the bug.

1. **Can the left operand hold the bit?** For a 64-bit mask, check `0 <= k && k < 64` before computing `1ULL << k` ([[BITS-02.02]]).
2. **Did you pick the builtin that matches the width?** `__builtin_popcount` on a `long long` cuts the number to 32 bits ([[BITS-02.02]]).
3. **Can the word be zero?** Guard the GCC builtins `__builtin_ctz` and `__builtin_clz` before calling them on zero ([[BITS-02.01]], [[BITS-02.02]]).
4. **Are the parentheses right?** `x & (x - 1) == 0` does not mean what it looks like ([[BITS-02.03]]).
5. **Does the greedy test cover the whole pattern?** Test `answer | bit`, not only `bit` ([[BITS-02.04]]).
6. **Did the prefix map start with the empty prefix, and did you look up before inserting?** ([[BITS-02.05]])
7. **Should the empty subset count?** If it should, process zero once and stop. For all masks with all their submasks, budget for `3^n` visits ([[BITS-02.06]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Lowest set bit as a value | `x & -x` |
| Index of the lowest set bit | `__builtin_ctzll(x)`, or `std::countr_zero(x)` |
| Number of ones | `__builtin_popcountll(x)`, or `std::popcount(x)` |
| Parity of the ones | `__builtin_parityll(x)`, or `std::popcount(x) & 1` |
| Index of the highest set bit | `63 - __builtin_clzll(x)`, or `std::bit_width(x) - 1` |
| Remove the lowest set bit | `x &= x - 1` |
| Is `x` a power of two | `x > 0 && (x & (x - 1)) == 0` |
| Visit every set bit | `while (x) { int i = __builtin_ctzll(x); ...; x &= x - 1; }` |
| Fill a table over masks | `t[m] = f(t[m & (m - 1)], __builtin_ctz(m))` |
| Subset test | `(a & b) == a` means `a` is a submask of `b` |
| All submasks of `m` | `for (s = m;; s = (s - 1) & m) { ...; if (!s) break; }` |
| Complement inside a mask | `m ^ s` |
| Subarray xor | `P[r] ^ P[l - 1]` with `P[0] = 0` |
| Build the maximum from the top | `for (b = 59; b >= 0; --b) if (reachable(ans \| 1LL << b)) ans \|= 1LL << b;` |

**Numbers to remember.** `2^20` is about `10^6`, `2^30` about `10^9`, `2^60` about `1.15 · 10^18`. A table of `2^20` entries of 8 bytes uses 8 MiB. The pairs (mask, submask) number `3^n`: `5 · 10^5` for `n = 12`, `1.4 · 10^7` for `n = 15`, `3.9 · 10^8` for `n = 18`. The chain `i += i & -i` has at most 60 steps below `2^60`.

**The three most common bugs.** A 32-bit constant or builtin used on a 64-bit value. A call of `ctz` or `clz` on zero. A prefix map without the empty prefix.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise the lowest bit and counting by it (01), building the best number by setting bits (02), prefix xor with a map of first occurrences (03) and a subset dynamic programme over submasks (04).

**Run your code locally.** Open `learn/work/BITS-02/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Ruler marks

Read `q` (`1 ≤ q ≤ 2·10^5`) and then `q` queries `l r` (`1 ≤ l ≤ r ≤ 10^18`). A very long ruler has a tick at every whole number. The tick at `x` is as long as the largest power of two that divides `x`, so the tick at 12 is 4 long and the tick at 7 is 1 long. For each query print the total length of the ticks at `l, l+1, ..., r`, modulo `1 000 000 007`, one answer per line.

**Sample input**

```input
3
1 8
5 12
10 10
```

**Sample output**

```output
20
20
2
```

<details class="spoiler">
<summary>Hint for 01</summary>

The tick at `x` has length `x & -x`. Count how many numbers up to `n` have the length `2^k`: they are divisible by `2^k` but not by `2^(k+1)`, so there are `⌊n / 2^k⌋ - ⌊n / 2^(k+1)⌋` of them. Let `F(n)` be the sum over `k` of that count times `2^k`, reduced modulo `10^9 + 7` term by term. The answer to a query is `F(r) - F(l - 1)`, with `MOD` added back if the difference is negative. Check on the sample: `F(8) = 4·1 + 2·2 + 1·4 + 1·8 = 20`.

</details>



#### 02 · Brightest number

Read `q` (`1 ≤ q ≤ 2·10^5`) and then `q` queries `l r` (`0 ≤ l ≤ r ≤ 10^18`). Among the integers from `l` to `r` inclusive, find the one whose binary form has the most ones. If several have the same number of ones, take the smallest of them. Print one number per query.

**Sample input**

```input
3
5 10
0 0
12 15
```

**Sample output**

```output
7
0
15
```

<details class="spoiler">
<summary>Hint for 02</summary>

Start at `x = l`. The expression `x | (x + 1)` switches on the lowest zero bit of `x`: it adds exactly one `1` and makes the smallest possible increase. While the result is still at most `r`, replace `x` by it. Each step gains a one, there are at most 60 steps, and stopping at the first step that would pass `r` keeps `x` as small as possible. Check on the sample `5 10`: `5 = 101` becomes `111 = 7`, and `7 | 8 = 15` is above 10, so the answer is 7.

</details>



#### 03 · Longest calm stretch

Read `n` and `K` (`1 ≤ n ≤ 2·10^5`, `0 ≤ K < 2^30`), then `n` integers `a_i` (`0 ≤ a_i < 2^30`). A stretch of the array is **calm** if the xor of its numbers equals `K`. Print the length of the longest calm stretch, or `0` if there is none.

**Sample input**

```input
6 6
4 2 7 1 6 3
```

**Sample output**

```output
5
```

<details class="spoiler">
<summary>Hint for 03</summary>

Let `P[i]` be the xor of the first `i` numbers, with `P[0] = 0`. The stretch from position `i + 1` to `j` has xor `P[j] ^ P[i]`, which equals `K` when `P[i] = P[j] ^ K`. To make the stretch long, `i` should be as small as possible, so keep only the **first** index at which each prefix value appeared. Put `P[0] = 0` in the map before the loop, look up `P[j] ^ K` for each `j`, and then record `P[j]` if it has not been seen. On the sample the prefixes are `0, 4, 6, 1, 0, 6, 5`, and `P[5] = 6` pairs with `P[0] = 0` for a stretch of length 5.

</details>



#### 04 · Best crews

Read `n` (`1 ≤ n ≤ 12`), then `2^n - 1` integers `s_1, s_2, ..., s_{2^n - 1}` (`-10^9 ≤ s_m ≤ 10^9`). The people are numbered `0` to `n - 1`. A crew is a non-empty set of people, written as a mask `m` where bit `i` is set if person `i` is in it. The score of crew `m` is `s_m`. Split all `n` people into crews, so that every person is in exactly one crew, and print the largest possible total score.

**Sample input**

```input
3
4 -1 3 5 -2 1 2
```

**Sample output**

```output
8
```

<details class="spoiler">
<summary>Hint for 04</summary>

Let `dp[m]` be the best total for the people in the set `m`, with `dp[0] = 0`. Do not start the other entries at 0: scores can be negative, and a person cannot be left out. Instead start them at the smallest 64-bit value and take a maximum. For a set `m`, choose the crew that contains its lowest person: it is `low | sub` for each submask `sub` of the others, including the empty one. Then `dp[m] = max(s[low | sub] + dp[m ^ (low | sub)])`. The double loop costs `3^12`, about half a million steps. The totals reach `1.2 · 10^10`, so use `long long`. On the sample (three people) the splits `{0}, {1}, {2}` and `{0, 1}, {2}` both give 8, the best total.

</details>



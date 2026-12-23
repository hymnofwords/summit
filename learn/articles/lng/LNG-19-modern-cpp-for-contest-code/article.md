## The 60-second version

**Will this line copy a value, refer to it or transfer its resources?** A structured binding with `auto` can copy a record, while `auto&` lets you edit its fields. Lambda captures make a similar choice. A `constexpr` function can run at compile time when used in a constant expression and can also run on ordinary input. Check compiler support before relying on extensions such as `__int128`.

- `auto` copies the type of its initialiser. `auto total = 0;` is an `int` and overflows at about 2·10^9: write `0LL`. `v.size()` is unsigned, so `a.size() - b.size()` wraps to 18446744073709551615 when `b` is longer. Convert to `long long` before you subtract ([[LNG-19.01]]).
- In a range loop, `auto x` copies, `auto& x` changes the element and `const auto& x` reads without a copy. Never `push_back` or `erase` inside the loop ([[LNG-19.02]]).
- `auto [a, b] = pair;` names the parts. It follows the same copy-or-reference rule, and for a struct it follows the member order, so reordering members silently changes the meaning ([[LNG-19.03]]).
- A lambda is `[captures](params) { body }`. `[x]` copies once, when the lambda is made. `[&x]` refers to the real variable. A lambda cannot call itself by name: pass it `self`, or use `std::function` ([[LNG-19.04]]).
- A template is code with a blank for the type. A concept such as `integral` refuses wrong types with a short message. In a bisection that sets `lo = mid`, round the middle up ([[LNG-19.05]]).
- `constexpr` builds small tables while compiling and `static_assert` checks them. `const` only means "not changed" ([[LNG-19.06]]).
- A move hands over a vector's buffer in `O(1)`. A copy costs `O(n)`. Pass big objects by `const&`, return by value, and never write `return std::move(local);` ([[LNG-19.07]]).
- `(__int128)a * b` is exact for 64-bit inputs. `(__int128)(a * b)` is already wrapped. Print and read it by hand ([[LNG-19.08]]).
- `mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());` once, as a global. Use `uniform_int_distribution`, not `%`, when the bias matters ([[LNG-19.09]]).
- `<bit>` has `popcount`, `countr_zero`, `bit_width` and `rotl` for unsigned types. `__builtin_popcount` takes 32 bits and drops the rest of a `long long` ([[LNG-19.10]]).

## Use this when

**You are about to write a sum, a product or a counter.** Check the type of its start value and of each factor. Read [[LNG-19.01]] and [[LNG-19.08]].

**A loop over a container is slow, or does nothing.** You copy each element, or you change a copy. Read [[LNG-19.02]] and [[LNG-19.07]].

**You need a small recursive search inside main.** Use a recursive lambda that takes `self`, or a `std::function`: [[LNG-19.04]].

**The same helper is needed for int and long long.** Write one template and constrain it: [[LNG-19.05]].

**A lookup table of squares, factorials, powers or a sieve is needed at the start.** Build it at compile time and check it with `static_assert`: [[LNG-19.06]].

**A program is correct but slow, and a vector is passed or stored by value.** Pass by reference, move, or return by value: [[LNG-19.07]].

**A product reaches 10^36, or a remainder needs a 120-bit product.** Use `__int128`, and print it with a helper: [[LNG-19.08]].

**An algorithm needs a random pivot, a shuffle or a hash seed.** Seed once from the clock, and use the distribution classes: [[LNG-19.09]].

**You count set bits, find the lowest or highest bit, or walk masks.** Use `<bit>` and the tricks `x & -x` and `(s - 1) & m`: [[LNG-19.10]].

**Not this article:**
- The containers and what each costs: [[LNG-17]] and [[LNG-18]].
- Constant factors, fast input and output, and memory layout: [[LNG-20]].
- How a heap or a balanced tree works inside: [[DS-04]].
- Bit tricks as a topic of their own, and bitmask dynamic programming: [[BITS-01]], [[BITS-02]] and [[DP-04]].

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first line that exposes the bug.

1. **Is any total, product or counter started with a plain 0 or 1?** Use `0LL` or `long long` ([[LNG-19.01]]).
2. **Is there a subtraction or comparison with size()?** Convert to `long long` first ([[LNG-19.01]]).
3. **Does a loop change its loop variable and expect the container to change?** Use `auto&` ([[LNG-19.02]]).
4. **Does a lambda capture a local by reference and outlive it?** Capture by value or by move ([[LNG-19.04]]).
5. **Does a template or a bisection loop forever or fail on two similar types?** Round the middle up, and name the type ([[LNG-19.05]]).
6. **Is a big object passed by value to a function that only reads it?** Use `const&` ([[LNG-19.07]]).
7. **Is a product cast after it is computed?** Cast one operand before the `*` ([[LNG-19.08]]).
8. **Does a builtin popcount get a long long, or a bit function get an int?** Use the unsigned 64-bit type ([[LNG-19.10]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| A 64-bit sum | `long long total = 0;` or `auto total = 0LL;` |
| A signed size | `int n = (int)v.size();` or `ssize(v)` |
| Read big things in a loop | `for (const auto& x : v)` |
| Change every element | `for (auto& x : v) x = f(x);` |
| Name the parts of a pair | `auto [k, c] = *it;` or `for (const auto& [k, c] : m)` |
| Comparator inline | `sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.x < b.x; });` |
| Recursive lambda | `auto dfs = [&](auto&& self, int u) -> void { ... self(self, v); };` then `dfs(dfs, 0);` |
| One helper for any integer | `template <integral T> T f(T x) { ... }` |
| A table built while compiling | `constexpr auto t = [] { array<int, N> a{}; ...; return a; }();` |
| Check a fact at build time | `static_assert(t[5] == 25);` |
| Hand a vector over | `v2 = std::move(v1);` |
| Exact 64-bit product | `(__int128)a * b` |
| Product mod m | `(ll)((__int128)a * b % m)` |
| Clock-seeded generator | `mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());` |
| Fair number in a range | `uniform_int_distribution<ll>(lo, hi)(rng)` |
| Shuffle | `shuffle(v.begin(), v.end(), rng);` |
| Number of 1 bits | `popcount(x)` with `x` unsigned |
| Lowest 1 bit | `x & -x`, or `countr_zero(x)` for its position |
| Floor of log2 | `bit_width(x) - 1` |
| All submasks of m | `for (s = m;; s = (s - 1) & m) { ...; if (!s) break; }` |

**Numbers to remember.** `int` stops at `2,147,483,647`. `long long` stops at `9.2·10^18`. `__int128` stops at `1.7·10^38`, which is 39 digits. A copy of a vector of `10^6` numbers moves 4 MB; a move moves three pointers. In a test on one PC, `10^8` calls of `mt19937_64` took about `0.15` seconds, and the remainder of a 128-bit product cost about five times a 64-bit remainder. `RAND_MAX` is `32767` on this compiler.

**The three most common bugs.** A sum that starts as plain `0`. A loop variable that copies when you wanted a reference. `(__int128)(a * b)` where the cast comes too late.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise a tally with structured bindings and a lambda sort (01), exact 128-bit sums and products with a printing helper (02), a compile-time table of powers (03), and the `<bit>` functions on unsigned 64-bit values (04). Plan about an hour and a half for all four.

**Run your code locally.** Open `learn/work/LNG-19/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Word tally

Read `n` (`1 ≤ n ≤ 2·10^5`), then `n` words of lowercase letters, each up to 20 letters long. Print every different word with the number of times it appears, one per line as `word count`. The word with the most copies comes first. If two words have the same count, the one that comes first in alphabetical order goes first.

**Sample input**

```input
7
the
cat
the
dog
cat
the
ant
```

**Sample output**

```output
the 3
cat 2
ant 1
dog 1
```

<details class="spoiler">
<summary>Hint for 01</summary>

Count with a `map<string, int>`, then copy the entries into a vector of pairs and sort with a lambda. The lambda compares the counts first (larger first) and the words second (smaller first). Loop with `for (const auto& [word, count] : rows)` to print.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — One word

```input
1
zebra
```

```output
zebra 1
```

**Test 2** — The same word four times

```input
4
same
same
same
same
```

```output
same 4
```

**Test 3** — Three different words, all with count one, in reverse order

```input
3
c
b
a
```

```output
a 1
b 1
c 1
```

**Test 4** — Two words with equal counts and different lengths

```input
5
b
aa
b
aa
ccc
```

```output
aa 2
b 2
ccc 1
```

</details>

#### 02 · Exact squares

Read `n` (`2 ≤ n ≤ 100`), then `n` numbers between `0` and `10^18`. Print two exact numbers on one line, separated by a space: the sum of the squares of all the numbers, and the largest product of two numbers taken from two different positions. A number may be equal to another one.

**Sample input**

```input
3
3 4 5
```

**Sample output**

```output
50 20
```

<details class="spoiler">
<summary>Hint for 02</summary>

One square can reach `10^36`, and a hundred of them `10^38`. That fits in `__int128` (about `1.7·10^38`) and not in `long long`. Cast **one operand** before you multiply: `(__int128)x * x`. The best product is the product of the two largest values. `cout` cannot print an `__int128`, so write a function that peels off digits with `% 10`.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — Two zeros

```input
2
0 0
```

```output
0 0
```

**Test 2** — Two numbers of the largest size

```input
2
1000000000000000000 1000000000000000000
```

```output
2000000000000000000000000000000000000 1000000000000000000000000000000000000
```

**Test 3** — One huge number and three small ones

```input
4
1000000000000000000 1 2 3
```

```output
1000000000000000000000000000000000014 3000000000000000000
```

**Test 4** — A hundred numbers of the largest size, so the sum is `10^38`

Set n to 100 and use 10¹⁸ for every entry. The largest product is 10³⁶. Adding 100 equal squares gives 10³⁸, still within signed 128-bit range. The checker supplies all 100 inputs and compares both decimal strings.

</details>

#### 03 · Ternary sums

Read `q` (`1 ≤ q ≤ 10^5`), then `q` numbers `x` between `0` and `10^18`. For each `x`, decide whether it can be written as a sum of **different** powers of three (`1`, `3`, `9`, `27`, and so on, each used at most once). Zero counts: it is the empty sum. Print `YES k`, where `k` is the number of powers used, or `NO`.

**Sample input**

```input
6
0
1
3
4
5
13
```

**Sample output**

```output
YES 0
YES 1
YES 1
YES 2
NO
YES 3
```

<details class="spoiler">
<summary>Hint for 03</summary>

Powers of three up to `10^18` are `3^0` to `3^37`: build them once in a `constexpr` table with a lambda, and add a `static_assert` for `3^37`. Then go from the largest power down: if `x` is at least the power, subtract it, and if `x` is still at least that power, the answer is `NO`. Another way: write `x` in base 3. The answer is `YES` exactly when every digit is `0` or `1`.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — The largest allowed number

```input
1
1000000000000000000
```

```output
NO
```

**Test 2** — Numbers whose base-three form contains a 2

```input
3
2
6
8
```

```output
NO
NO
NO
```

**Test 3** — `3^37` and the number after it

```input
2
450283905890997363
450283905890997364
```

```output
YES 1
YES 2
```

**Test 4** — Zero three times

```input
3
0
0
0
```

```output
YES 0
YES 0
YES 0
```

</details>

#### 04 · Mask facts

Read `q` (`1 ≤ q ≤ 10^5`), then `q` numbers `x` between `0` and `2^64 − 1` (use an unsigned 64-bit type). For each, print four numbers on one line: how many bits of `x` are `1`, the position of the lowest `1` bit, the position of the highest `1` bit, and the value you get when you rotate `x` left by one place inside 64 bits (the top bit moves to the bottom). Positions count from `0` at the right. When `x` is `0`, print `-1` for both positions and `0` for the rotation.

**Sample input**

```input
3
0
1
40
```

**Sample output**

```output
0 -1 -1 0
1 0 0 2
2 3 5 80
```

<details class="spoiler">
<summary>Hint for 04</summary>

With `<bit>`: `popcount(x)`, `countr_zero(x)` for the lowest position, `bit_width(x) - 1` for the highest, and `rotl(x, 1)`. All need an `unsigned long long`. For `x = 0` the library returns `64` for `countr_zero`, so handle zero first. Do not use `__builtin_popcount` on a 64-bit value: it keeps only 32 bits.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — All 64 bits set

```input
1
18446744073709551615
```

```output
64 0 63 18446744073709551615
```

**Test 2** — Only the top bit set, so the rotation wraps

```input
1
9223372036854775808
```

```output
1 63 63 1
```

**Test 3** — Values around `2^32`

```input
3
4294967296
4294967295
4294967297
```

```output
1 32 32 8589934592
32 0 31 8589934590
2 0 32 8589934594
```

**Test 4** — A small number and a large power of two

```input
2
6
1099511627776
```

```output
2 1 2 12
1 40 40 2199023255552
```

</details>

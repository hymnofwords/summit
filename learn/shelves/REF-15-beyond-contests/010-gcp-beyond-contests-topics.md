---
id: REF-15.010
title: "Guide to Competitive Programming beyond contests: Python as a second tool, and contests in the age of AI"
level: L8
book: GCP
pages: [1, 1]
---

> [!pause] Not needed for contests
> Learn uses C++ for solutions. Python helps next to it: for tests, for guesses, for very large numbers. How Learn uses it for stress tests stands in [[CON-08]].

> [!picture] Two tools on the belt
> One cuts metal, the other opens letters.
>
> | Belt | Languages |
> |---|---|
> | Angle grinder: strong, needs care | C++: fast, needs types and compiling |
> | Pocket knife: always at hand | Python: ten lines, runs at once |
> | Nobody opens letters with the grinder | A test generator does not need to be fast |
> | Nobody cuts steel with the knife | `n = 10⁶` with nested loops does not suit Python |

### How slow is it really?

Measured on the machine on which Learn was written, with Python 3.12:

| What | Time |
| --- | --- |
| Loop with a million rounds and a small calculation | 45 ms |
| Sieve up to 10 million with slices | 52 ms |
| Insert 50,000 elements at the **front** of a list | 225 ms |
| The same with `deque` | 1 ms |
| Subset sums of 1,000 numbers as bits of one big number | 7 ms |

A plain Python loop makes about 10 to 25 million simple rounds per second. C++ makes hundreds of millions to a billion. So the rule is: **whatever the library does in one call is fast; whatever you do in a loop of your own is slow.** `sum`, `sort`, `max`, slices and set operations run in C inside.

### Reading and calculating

- Whole input at once: `data = sys.stdin.buffer.read().split()`. `input()` in a loop of 200,000 lines is several times slower.
- Whole numbers have **no upper limit**. No overflow, and `2**100` just works. But numbers with thousands of digits are no longer calculated in one step.
- `−7 // 2` is −4 and `−7 % 3` is 2. Python rounds down, while C++ rounds towards 0 and gives −3 and −1. Take care when you carry code over.
- `pow(3, -1, 7)` is 5, the inverse. `pow(a, b, m)` is fast exponentiation.
- `math.isqrt(n)` is the exact whole root, `math.comb(50, 25)` a binomial number, `Fraction(1, 3) + Fraction(1, 6)` exactly `1/2`.

### Structures

| C++ | Python | Note |
| --- | --- | --- |
| `vector` | list | `append` and `pop` at the end are quick, `insert(0, x)` is slow |
| `deque` | `collections.deque` | quick at both ends |
| `unordered_map` | `dict` | keys must not change: tuples yes, lists no |
| counting with a map | `Counter` | `Counter("abracadabra").most_common(2)` gives a: 5, b: 2 |
| `priority_queue` | `heapq` | smallest on top; for the largest store `−x` |
| `set` (sorted) | — | **does not exist** |
| `lower_bound` | `bisect_left` | on a sorted list |

**Without a sorted set** you must go round it: a heap with lazy deletion; or read all input first and use a Fenwick tree over the ranks; or a sorted list with `bisect.insort`, which moves elements but does so quickly up to about `10⁵` of them.

### Recursion

By default Python stops at a depth of about 1,000. `sys.setrecursionlimit(10**6)` raises that, but the real stack may still overflow. For trees with `10⁵` vertices write a loop with a stack of your own ([[TR-02.05]]).

`@lru_cache(None)` above a function turns it into a DP with memory. `fib(90)` then gives 2880067194370816120 at once. For testing a recurrence that is unbeatable: you write only the formula.

### Making a slow loop quick: the sieve

The usual sieve crosses out multiples in an inner loop. In Python that loop costs most of the time. A slice does the same in one call: `s[i*i::i] = bytes(len(range(i*i, n + 1, i)))` sets all multiples of `i` from `i²` on to 0, inside the library. That is how the 52 ms for 10 million came about, with 664,579 primes found. The number of steps is the same as before. Only the place where they run has changed: from the slow outside to the fast inside.

The same thought helps elsewhere: `"".join(parts)` instead of `+=` in a loop, `max(a)` instead of comparing by hand, `sorted(a, key=…)` instead of your own merge sort.

### Three places where Python beats C++ for you

**1. Test generators and comparison.** Ten lines make random inputs, start both programs and compare. See [[CON-08]].

**2. Finding polynomials.** You have a slow program and the values for `n = 1, 2, 3, 4`: 1, 5, 14, 30. Is there a formula? With `Fraction` one fits a polynomial exactly through the points: coefficients 0, 1/6, 1/2, 1/3. So `n/6 + n²/2 + n³/3 = n(n + 1)(2n + 1)/6`: the sum of squares. Always check with a further value: for `n = 5` it says 55, and `30 + 25 = 55` ✓. The method behind it is in [[ALG-05.04]].

**3. Bits in one huge number.** Which sums can be made from 1,000 numbers? `b = 1`, and for each number `b |= b << x`. Bit `s` says whether the sum `s` works. That is the bitset of [[DS-16.03]], as long as you like, in 7 ms.

### Will computers end contests?

Laaksonen's book asks what happens now that AI systems solve many contest problems. It gives one such problem to a chat system, and gets a correct solution with an explanation. His answer has three parts:

- **Chess** went through this in 1997. No human beats a good program any more, and yet more people play than ever.
- **On site**, as at the olympiad or ICPC, the internet is closed. There counts what you can do yourself. **Online** it is hard to check, and rankings lose some of their meaning.
- **The purpose** of contests was never the solved task; solutions have always been available. It is what happens in your head on the way.

What follows for practice? A help that thinks **for** you takes away the exercise. A help that asks questions, finds a counterexample to your idea or explains an error **after** your attempt adds to it. A useful rule: first 30 to 60 minutes of your own, then the smallest hint, and in the end always write the code yourself from an empty page. And in a running rated contest: read the rules of the site. Most forbid it.

**1. Prediction.** What does `[[0] * 3] * 2` do if you then set `g[0][0] = 1`?

<details class="answer">
<summary>Answer</summary>

Both rows show 1: `[[1, 0, 0], [1, 0, 0]]`. The outer `* 2` copies only the reference to the same row. Right is `[[0] * 3 for _ in range(2)]`.

</details>

**2. Transfer.** Your Python solution needs 6 s, the limit is 2 s. What do you try, in which order?

<details class="answer">
<summary>Answer</summary>

Read the input in one go; replace loops of your own by library calls or slices; choose PyPy if the site offers it; otherwise write it in C++. If the complexity is too large, none of this helps.

</details>

> [!watch] `if x in list` inside a loop
> The search in a list goes through all elements. With 100,000 look-ups in 100,000 elements that is `10¹⁰` steps. A `set` answers in one step.

> [!watch] Comparing decimals
> `0.1 + 0.2 == 0.3` is false in Python as well. The numbers are the same as in C++ ([[LNG-04.06]]).

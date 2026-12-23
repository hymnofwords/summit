---
id: NT-03.07
title: "A mint type"
level: L3
hard: false
prereqs: [NT-03.06]
cues: ["a mint type", "modular int struct", "operator overloading for modular arithmetic", "modint", "struct that keeps the value reduced", "write a + b * c without any %", "Mint division with operator/", "static constexpr MOD", "implicit conversion from long long", "reading and printing a Mint", "dp with Mint", "sum of products of subsets", "probability as Mint fraction", "int overflow before the Mint constructor", "template modulus"]
---

> [!story] The wired calculator
> Dorota's shop calculator has a quirk. Every key was rewired so that its answer is wrapped before it is shown: the add key subtracts the limit when the sum goes over, the minus key adds it back when the result dips below zero, the times key keeps only the remainder, and the divide key multiplies by the card of rates. Dorota no longer thinks about wrapping. She types `a + b * c / d` the way the textbook writes it, and the display always shows a number between 0 and the limit minus one.

A `Mint` is that calculator in C++. It is a small struct that holds one number, always reduced, and whose operators do the reduction inside. Once it exists, a counting solution reads like the formula it implements, and a whole class of bugs (a forgotten `%`, a negative remainder, a product that overflows) disappears into the few lines of the struct. This last article of the chapter builds a `Mint` from the tools of [[NT-03.02]] to [[NT-03.06]], uses it in two problems, and lists the traps it adds.

### The picture: a calculator with wired keys

> [!picture] Plain typing, wrapped results
> Every key does its operation and then wraps the result into `0..MOD-1`. The user never sees an unwrapped number. In the program the number is the field `v`, the keys are the operators, and the rule "always in range" is an **invariant** that every function keeps.
>
> | On the calculator | In the struct |
> |---|---|
> | the display | the field `v`, always in `0..MOD-1` |
> | the add key | `operator+`: add, subtract `MOD` if too big |
> | the minus key | `operator-`: subtract, add `MOD` if below 0 |
> | the times key | `operator*`: multiply, then `% MOD` |
> | the divide key | `operator/`: multiply by `inverse()` |
> | typing a number | the constructor: any `long long`, negatives included, reduced at once |
> | the wrap rule | the invariant `0 <= v < MOD` |

![Four keys plus, minus, times and divide each lead down to a wide box saying the stored value is always in 0 to MOD minus 1. Below it a note says you write a plus b times c over d as plain code.](img/calculator.svg)

Here is the effect on a real loop. The numbers `2, 3, 5` are added to a growing family of subset sums modulo 7: `e1`, `e2` and `e3` are the sums of the products of all 1, 2 and 3-element subsets.

{{trace: NT-03/mint.trace.md}}

Each row updates `e3`, `e2`, `e1` in that order, so that every update still sees the old value of the row below. After all three numbers `e1 = 3`, `e2 = 3`, `e3 = 2`, which are `10`, `31` and `30` reduced modulo 7. With a `Mint` the inner line is `e[j] += a * e[j - 1]`.

### The idea in plain words

**Why wrap it.** In a longer program every `+` and `*` on residues needs the same care ([[NT-03.01]] to [[NT-03.03]]). Writing `(a * b + c) % MOD` by hand in a hundred places guarantees that one day you forget one. A struct puts the care in one place.

**What it holds.** One `long long v` with the invariant `0 ≤ v < MOD`. Every constructor and every operator must leave the invariant true.

**The constructor.** `Mint(long long x)` reduces any integer, negative ones included: `((x % MOD) + MOD) % MOD`. This single line is the answer to the "negative remainder" bug of [[NT-03.02]]. It also lets you write `Mint a = 5;` and `a * 2`.

**The operators.**
- `+=`: `v += o.v; if (v >= MOD) v -= MOD;`
- `-=`: `v -= o.v; if (v < 0) v += MOD;`
- `*=`: `v = v * o.v % MOD;`
- `/=`: multiply by `o.inverse()`, where `inverse()` is `power(MOD - 2)`.

The binary operators `+ - * /` are built from the compound ones: take the left operand by value and apply `+=`.

**The power.** The square-and-multiply loop of [[NT-03.04]] with `Mint` values. Its `result` starts at `Mint(1)`, so `x.power(0)` is 1.

**Input and output.** Reading goes through the constructor (`Mint(x)`), so inputs of any size and sign are reduced. Output prints `v`. Either overload `operator<<` and `operator>>`, or read a `long long` and print `.v`.

**Where it is slower.** Every `+` has a branch and every `*` a division. A tight loop of lazy `long long` additions can be several times faster than the same loop in `Mint`. For counting problems with up to about `10⁸` operations the difference is rarely visible.

**Which modulus.** A compile-time constant `static constexpr long long MOD = 1'000'000'007;` is the simplest and fastest. For problems with two moduli, make `Mint` a template on the modulus: `template<long long M> struct ModInt`. For a modulus read at run time, keep it in a static variable instead of a constant.

### A tiny example by hand

Use `MOD = 7` for the pencil work, with `Mint`-style steps.

- `Mint a = 12` stores `5`. `Mint b = -3` stores `4` (`-3 + 7`).
- `a + b = 9 → 2`. `a - b = 1`. `b - a = -1 → 6`.
- `a * b = 20 → 6`.
- `a / b = 5 · 4⁻¹`. The inverse of 4 modulo 7 is 2, so `5 · 2 = 10 → 3`. Check: `3 · 4 = 12 ≡ 5`.

The elementary symmetric sums of `[2, 3, 5]` modulo 7 start with `e = [1, 0, 0, 0]` (the empty subset has product 1). After adding the number 2 the row is `[1, 2, 0, 0]`. After 3: `e2 += 3 · e1 = 6`, `e1 += 3 · e0 = 3`, so `[1, 5, 6, 0]` (with `e1 = 2 + 3`). After 5: `e3 += 5 · 6 = 30 → 2`, `e2 += 5 · 5 = 25 → 6 + 25 = 31 → 3`, `e1 += 5 → 3`. The final row is `[1, 3, 3, 2]`, as in the trace.

### The precise version

The whole struct:

{{code: NT-03/snippets.cpp region=mint}}

Read it top to bottom. The comment on `v` states the invariant. The constructor takes any `ll`. `+=`, `-=`, `*=` each end with `v` back in range. `power` and `inverse` reuse the loop of [[NT-03.04]] and the recipe of [[NT-03.05]]. The `friend` operators copy the left operand (passed by value) and apply the compound one, so `a + b` leaves both `a` and `b` unchanged.

Using it reads like mathematics:

- `Mint x = a * b + c;`
- `Mint average = total / Mint(n);`
- `Mint p = Mint(a1) / Mint(b1);`

The next run checks the duel formula used in E2 against a long sum, with ordinary decimals:

{{code: NT-03/duel.run.md}}

For the first four rows the sum of 3,000 rounds equals the closed form to ten digits. The slow case `1/100` against `1/99` also matches, because the rounds are many enough.

### Why it works

**In one breath.** Each operator takes two numbers in range and returns a number in range that is congruent to the true result, so by induction every expression built from them is the right residue.

**The full argument.**

*Claim 1 (the invariant holds).* The constructor reduces into `0..MOD-1`. For `+=`: both `v` are in `0..MOD-1`, the sum is below `2 MOD`, and at most one subtraction brings it back. For `-=`: the difference is above `-MOD`, and one addition fixes a negative. For `*=`: a product of two numbers below `MOD` is below `MOD²`, which fits in 64 bits for `MOD = 10⁹ + 7`, and `%` brings it into range.

*Claim 2 (each operator is correct).* The results are congruent to the true sum, difference and product by [[NT-03.01]] and [[NT-03.03]]. Division multiplies by the inverse found by Fermat ([[NT-03.05]]) and is correct when the divisor is not 0.

*Claim 3 (expressions compose).* An expression is a tree of operators. By induction on the tree, each node holds the residue of the true value of its subtree.

**Check on the tiny example.** The trace gives `e = [3, 3, 2]` modulo 7 and the exact values are `10`, `31`, `30`.

### What it costs

Each operation costs about as much as the matching raw code, plus a function call that the compiler inlines. There is no extra memory: a `Mint` is one `long long`. A vector of one million `Mint` takes 8 MB.

### Example problem E1: sums of products over subsets

> **Problem.** You are given `n` integers `a_i` and a number `K`. For each `j` from 1 to `K`, print the sum, over all choices of `j` of the `n` positions, of the product of the chosen numbers, modulo `1 000 000 007`.
>
> Limits: `1 <= K <= n <= 2000`, `|a_i| <= 10^18`.
>
> Sample input: `3 3` and `2 3 5`. Sample output: `10 31 30`.

For `j = 2` the pairs give `2·3 + 2·5 + 3·5 = 31`. For `j = 3` the one triple gives 30.

**Plan.**
1. **State.** `e[j]` is the sum over all `j`-element subsets of the numbers seen so far. `e[0] = 1`.
2. **A new number** `a`. It either stays out of a subset (nothing changes) or joins a subset of `j - 1` older numbers (adds `a · e[j - 1]`). So `e[j] += a · e[j-1]`.
3. **Order.** Go `j` from `K` down to 1, so that `e[j - 1]` still has its old value when it is used.
4. **Output.** `e[1] ... e[K]`.

{{code: NT-03/esym.teach.cpp region=solve}}

The teaching version uses plain `long long` and reduces each number at the start, since the inputs may be negative.

The program was compared with a brute-force program that visits every subset of the numbers (at most 9 of them) and multiplies them modulo `10⁹ + 7` in 128-bit arithmetic. The 1,000 random inputs have 1 to 9 numbers and a random `K` up to `n`, with small signed values, values a little above `10⁹ + 7`, or values up to `±10¹⁸`. The hand-made inputs include one number (5 and `-5`), three numbers `2 3 5` with `K = 3` and `K = 2`, four numbers where the first is the modulus itself, four copies of `-1` with `K = 2`, the pair `10¹⁸`, `-10¹⁸`, and five zeros.

**Cost.** `O(nK)` time and `O(K)` memory: for the limits, about 4 million steps.

**Contest version.** The same loop with the `Mint` of this article. The inner line shrinks to `e[j] += a * e[j - 1];`, and the negative numbers are handled by the constructor.

{{code: NT-03/esym.contest.cpp region=snippet}}

### Example problem E2: the duel

> **Problem.** Two players take turns shooting at a target, player A first. A hits with probability `a1/b1`, B with probability `a2/b2`. The game ends at the first hit. You are given `q` queries `a1 b1 a2 b2`. For each, print the probability that A wins, as a fraction reduced modulo `1 000 000 007`.
>
> Limits: `1 <= q <= 10^5`, `1 <= a1 <= b1 <= 100`, `1 <= a2 <= b2 <= 100`.
>
> Sample input: `2`, then `1 2 1 2` and `1 1 1 1`. Sample output: `666666672` and `1`.

If both hit with probability one half, A wins with probability `1/2 + 1/8 + 1/32 + ... = 2/3`. Modulo `p` that is `2 · 3⁻¹ = 2 · 333333336 = 666666672`. If A always hits, he wins on the first shot: probability 1.

**Plan.**
1. **Probabilities.** `p = a1/b1`, `q = a2/b2`, as `Mint` fractions.
2. **Geometric series.** A wins on the first shot, or both miss and the game restarts: `W = p + (1-p)(1-q) W`. Solving, `W = p / (1 - (1-p)(1-q))`.
3. **One line.** With `Mint` this is exactly the formula.

{{code: NT-03/duel.teach.cpp region=solve}}

Here the struct is shown in a shorter form with only what the problem needs. The function `probabilityAWins` has the same shape as the maths. The denominator `1 - (1-p)(1-q)` is never 0 modulo `p` for these limits, because as an exact fraction it equals `(a1 b2 + a2 b1 - a1 a2) / (b1 b2)`, whose numerator is at least 1 and below `10⁹ + 7`.

The program was compared with a brute-force program that works with the exact fraction `a1 b2 / (a1 b2 + a2 b1 - a1 a2)`, reduces it by the gcd, and inverts the denominator with the extended Euclid algorithm. The 1,000 random inputs have 1 to 5 queries with bounds up to 6, 20 or 100. The hand-made inputs include `1/1` against `1/1`, one half each, one sixth each, one in a hundred each, a certain hit by A against a one-in-a-hundred B, a one-in-a-hundred A against a certain B, and the pairs `1/3, 1/2` and `2/3, 3/4`.

**Cost.** `O(log p)` per query.

**Contest version.** Multiply the formula top and bottom by `b1 b2`, which leaves one division of two small integers.

{{code: NT-03/duel.contest.cpp region=snippet}}

### Where the picture breaks

- **A calculator shows a number.** A `Mint` looks like an `int`, but it is not one. `Mint(5) < Mint(7)` is not defined here, and comparing the stored values `v` says nothing about the true sizes.
- **The calculator never overflows.** The wrap happens after the operation. If the **inputs** to the constructor were already overflowed (`Mint(a * b)` with `int a, b`), the damage is done before the calculator sees it.
- **Every key was wired.** If you add an operator without keeping the invariant (for example `operator++` that forgets to wrap), the calculator silently shows out-of-range numbers.
- **One shop, one limit.** The modulus is fixed in the struct. A program with two moduli needs two types.

### Mistakes and misconceptions

> [!watch] Overflow before the constructor
> `Mint(a * b)` with `int a, b` multiplies in `int` first. Write `Mint(a) * Mint(b)`, or `Mint(1LL * a * b)`.

> [!watch] Dividing by a zero Mint
> `Mint(5) / Mint(0)` computes `0^(MOD-2) = 0` and returns 0 without complaint. Make sure the divisor is not zero.

> [!watch] Printing the struct
> Without an `operator<<`, `cout << x` does not compile, and `printf("%lld", x)` is undefined. Print `x.v`, or add the stream operator.

> [!watch] Forgetting the order of updates
> In the subset loop `j` must run downwards. Run upwards and `e[j - 1]` has already been updated with the same number, so each number can join a subset twice.

> [!watch] Using `Mint` where speed matters most
> In a loop of `10⁹` simple additions, the branch in `operator+=` shows. For hot loops reduce lazily with plain `long long`, and keep `Mint` for the rest.

> [!watch] Initialising with `0` instead of `1` for a product
> A default `Mint` is 0. A product accumulator must start at `Mint(1)`, or the whole product stays 0.

> [!watch] Copying the modulus into a type used with another modulus
> If you use `998244353` in one part and `10⁹ + 7` in another, two `Mint` types are needed, and mixing them in one expression must not compile. A template on the modulus makes the compiler enforce this.

### Check yourself

**1. Predict.**
With `MOD = 10⁹ + 7`, what does `Mint(-1).v` print, and `(Mint(3) - Mint(5)).v`?

<details class="answer">
<summary>Show answer</summary>

`Mint(-1).v = 1000000006`. `3 - 5 = -2`, so `(Mint(3) - Mint(5)).v = 1000000005`.

</details>

**2. Find the bug.**
A function loops `for (int j = 1; j <= K; ++j) e[j] += a * e[j - 1];` to add a number `a` to the subset sums. What is wrong?

<details class="answer">
<summary>Show answer</summary>

`j` runs upwards, so `e[j - 1]` was already updated with the same `a`. Each number can then be used several times in one subset. Run `j` from `K` down to 1.

</details>

**3. Another bug.**
A program reads `int a, b;` up to `10⁹` and prints `(Mint(a * b)).v`. For `a = b = 10⁹` what is wrong?

<details class="answer">
<summary>Show answer</summary>

`a * b` is `10¹⁸`, computed in `int`: overflow, undefined behaviour, and a wrong number before `Mint` is constructed. Write `Mint(a) * Mint(b)`.

</details>

**4. Count by hand.**
Using the update rule, compute `e1`, `e2` for the numbers `1, 2, 3` modulo 100.

<details class="answer">
<summary>Show answer</summary>

Start `[1, 0, 0]`. After 1: `e2 = 0 + 1 · 0 = 0`, `e1 = 1`. After 2: `e2 += 2 · 1 = 2`, `e1 += 2 = 3`. After 3: `e2 += 3 · 3 = 9 → 11`, `e1 += 3 → 6`. So `e1 = 6` and `e2 = 11 = 2 + 3 + 6`.

</details>

**5. Closed form.**
In the duel, if A hits with probability 1/2 and B with probability 1/3, what is the probability that A wins?

<details class="answer">
<summary>Show answer</summary>

By the closed form `a1 b2 / (a1 b2 + a2 b1 - a1 a2)` with `(a1, b1, a2, b2) = (1, 2, 1, 3)`: `3 / (3 + 2 - 1) = 3/4`. Modulo `p` the answer is `3 · 4⁻¹`.

</details>

**6. What is the invariant?**
Name the one fact about `v` that every function of `Mint` must preserve, and say what breaks if one function does not.

<details class="answer">
<summary>Show answer</summary>

`0 <= v < MOD`. If a function leaves `v` out of range (for example negative), a later product may overflow or a printed answer may be negative or `≥ MOD`, and the bug appears far from its source.

</details>

### Variants and extensions

- **Template on the modulus.** `template<long long M> struct ModInt` lets one program use two moduli, and the compiler rejects mixing them.
- **Run-time modulus.** Keep `MOD` in a static variable; the cost is a memory read per operation.
- `Mint` **with** `int` **storage.** Store `unsigned int` and widen to `unsigned long long` in the product; this halves the memory of large tables.
- **Montgomery form.** Store the number in a scaled form so that the product needs no division; a speed-up for the number-theoretic transform.
- **Tables of factorials.** A `Mint` vector of factorials and inverse factorials makes counting formulas cheap ([[CMB-01]]).

### What to practise next

- **Drill 1:** rewrite the subset-sum loop of this article for `K = n` and check that `e_n` is the product of all numbers.
- **Drill 2:** add `operator++`, `operator--` and `operator-` (unary) to the struct, keeping the invariant.
- **Drill 3:** solve the duel for three players shooting in turn, using `Mint` for the three probabilities.

### Quick recap

- A `Mint` stores one residue and keeps the invariant `0 <= v < MOD` in every constructor and operator.
- The constructor reduces any `long long`, negatives included; `+=`, `-=`, `*=` use one comparison or one `%`; `/` multiplies by the inverse.
- The code reads like the formula: `a + b * c / d`, with no `%` outside the struct.
- Convert before multiplying. In `Mint(a * b)`, the original operands multiply first. With two 32-bit integers equal to 50,000 this already overflows. In `Mint(a) * Mint(b)`, the class performs the multiplication in its wider type.
- Division by a zero residue returns 0 silently; check denominators.
- In a loop over subset sums, run the index downwards so each number is used once.

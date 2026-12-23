---
id: NT-03.01
title: "Why answers are printed modulo 10^9+7 or 998244353"
level: L3
hard: false
prereqs: [ADH-01]
cues: ["print the answer modulo 10^9+7", "answer modulo 998244353", "the answer may be large, print it modulo", "why 1000000007", "remainder of a huge count", "congruence a ≡ b (mod m)", "result does not fit in 64 bits", "keep numbers small by reducing after every step", "negative remainder in C++", "is the answer exact or only a remainder", "factorial modulo m", "sum of products modulo p", "modulus that is prime", "int overflow when adding two residues", "product of two residues fits in long long"]
---

> [!story] The lighthouse counter
> Ines keeps a lighthouse. A visitor climbs the stair and asks, "How many steps are there in all?" The stair is a spiral with seven steps to a turn, and the lighthouse is very tall. Ines does not keep a huge tally book. She writes on a card: "17 steps climbed so far: two full turns and step three." When the visitor climbs another 40 steps she does not recount. She adds 40 to 17, gets 57, and works out that 57 is eight turns and step one. The number of turns grows without limit. The step number never leaves 0 to 6.

Competitive programs meet the same problem. A counting question asks "in how many ways?", and the honest answer is an integer with a million digits. The judge does not want a million digits. It asks for the answer modulo `10⁹ + 7`, which is only "which step of the stair am I on". This article explains why that is a fair question, why those two particular numbers are used, what the remainder keeps and what it throws away, and how to carry out the first few steps without losing a single count to overflow.

### The picture: a spiral stair

> [!picture] Forget the turns, keep the step
> A spiral stair has `m` steps to a turn. Climbing `n` steps puts you on step `n mod m` of some turn. How many turns you have made does not change what the next step looks like: the stair repeats. A remainder is the position on the repeating stair. Two climbs that end on the same step are called **congruent**.
>
> | On the stair | In a program |
> |---|---|
> | `m` steps to a turn | the modulus `m` |
> | total steps climbed `n` | the true answer, possibly enormous |
> | the step you stand on | `n mod m`, a number from 0 to `m - 1` |
> | the number of full turns | `n / m` (thrown away) |
> | climbing 40 more steps | adding 40, then taking the remainder |
> | two climbers on the same step | `a ≡ b (mod m)`: `m` divides `a - b` |
> | Ines's card | the reduced value you keep instead of the true one |

![A spiral stair drawn as three rows of seven steps numbered 0 to 6, one row for each turn. Step 17 is on the third row at step number 3 and is highlighted, with the note that 17 is two full turns plus 3.](img/stair.svg)

The table below shows how fast the true answer runs away, and how the reduced one stays tame. These are the factorials, the number of ways to line up `n` different people.

{{trace: NT-03/reduce.trace.md}}

From `21!` on, the exact value no longer fits in a signed 64-bit integer, which holds numbers up to about `9.2 · 10¹⁸`. The right-hand column never grows past `10⁹ + 6`. It is the same number viewed through the stair.

### The idea in plain words

**What the remainder is.** For a positive whole number `m`, the remainder of `a` when divided by `m` is written `a mod m`. It is the one number in `0, 1, ..., m - 1` that differs from `a` by a multiple of `m`. For example `75 mod 17 = 7`, because `75 = 4 · 17 + 7`. Two numbers `a` and `b` are **congruent modulo** `m` when they have the same remainder, which is the same as saying that `m` divides `a - b` ([[book:PAPS:301|PAPS, congruence]]). We write `a ≡ b (mod m)`.

**Why the judge asks for it.** Counts grow fast. The table of digits of `n!` below shows that `1,000,000!` has more than five million digits. Storing such a number costs megabytes and each addition costs millions of steps. A remainder keeps the answer small, and it is still a faithful summary: if two solutions give the same remainder, they very probably give the same answer. The judge can compare one small number.

{{code: NT-03/digits.run.md}}

**What is kept.** Remainders respect addition, subtraction and multiplication. If you know `a mod m` and `b mod m`, you know `(a + b) mod m`, `(a - b) mod m` and `(a · b) mod m` without ever seeing the big numbers. The book formulas read `(x + y) mod m = (x mod m + y mod m) mod m`, and the same for `-` and `·` ([[book:CPH:211|CPH, modular arithmetic]]). This is the whole reason the trick works.

**What is lost.** Comparisons and sizes. From `a mod m` you cannot tell whether `a` is bigger than `b`. You cannot take the integer part of a quotient, the square root, or the maximum. The remainder is only for the last step of a computation that uses `+`, `-` and `·`. Division can be recovered, but it needs a new idea ([[NT-03.05]] and [[NT-03.06]]).

**Why** `10⁹ + 7`. This number is the first prime above one billion. Three of its properties matter in code.

1. **It fits in** `int` **after an addition.** Two residues are below `10⁹ + 7`, so their sum is below `2,000,000,014`, which is less than `2,147,483,647`, the limit of a 32-bit `int`.
2. **A product fits in** `long long`. Two residues give a product of at most `(10⁹ + 6)² ≈ 1.0 · 10¹⁸`, well below `9.2 · 10¹⁸`. So `a * b % MOD` needs no wider type.
3. **It is prime.** Every residue except 0 then has a multiplicative inverse. This will matter from [[NT-03.05]] on, because it makes division possible.

**Why** `998244353`. It is also a prime below `2³⁰`, so the same two size facts hold. It equals `119 · 2²³ + 1`, which makes it the favourite for problems that use fast polynomial multiplication (the number-theoretic transform), a topic for a later chapter. For this article it is another safe prime.

**How you read the statement.** The sentence "print the answer modulo `10⁹ + 7`" means: let `N` be the true count; print `N mod (10⁹ + 7)`. The output is always a whole number from `0` to `10⁹ + 6`. It can be 0 even when the true answer is not 0. It is never negative.

**One habit.** Reduce after every addition and every multiplication. Never let an intermediate value wait for a `%` at the end: the value would overflow long before you got there.

### A tiny example by hand

Work modulo 7, the number of steps in a turn of the stair.

- `17 mod 7 = 3`, since `17 = 2 · 7 + 3`.
- `40 mod 7 = 5`, since `40 = 5 · 7 + 5`.
- Climbing both: `17 + 40 = 57`, and `57 = 8 · 7 + 1`, so `57 mod 7 = 1`.
- Using only the remainders: `3 + 5 = 8`, and `8 mod 7 = 1`. Same answer.
- Multiplying: `17 · 40 = 680 = 97 · 7 + 1`, so `680 mod 7 = 1`. With remainders: `3 · 5 = 15`, and `15 mod 7 = 1`. Same again.

You never needed the big numbers. This is the habit to keep: reduce, then work with the small numbers.

### The precise version

The three safe operations for residues below `MOD = 1 000 000 007`, in `long long`:

{{code: NT-03/snippets.cpp region=mod-basics}}

`residue` brings any integer, negative ones included, into `0` to `MOD - 1`. In C++ the sign of `a % m` follows the sign of `a`, so `-1 % MOD` is `-1`, not `MOD - 1`. The extra `+ MOD` and second `%` repair that.

For two residues already in range, `addMod` and `subMod` need only one comparison each. `mulMod` is one `%`, because the product is below about `1.0 · 10¹⁸`.

The next table shows where each type stops being enough. For a modulus `m` the largest product of two residues is `(m - 1)²`.

{{code: NT-03/overflow.run.md}}

The experiment samples a few moduli. The last safe row in a sample need not be the exact boundary. For the worst product, square the largest residue, m − 1. A signed 64-bit integer holds that square through m = 3,037,000,500. At the very next modulus it can overflow. A modulus of one trillion needs wider arithmetic for the worst case ([[NT-03.03]]).

### Why it works

**In one breath.** Replacing a number by its remainder before adding or multiplying changes the sum or product only by a multiple of `m`, so the final remainder is the same.

**The full argument.** We prove it for multiplication. Addition and subtraction are the same with fewer steps.

*Claim: `(a · b) mod m = ((a mod m) · (b mod m)) mod m`.* Write `a = q₁ m + r₁` and `b = q₂ m + r₂` with `r₁ = a mod m` and `r₂ = b mod m`. Multiply: `a · b = q₁ q₂ m² + q₁ m r₂ + q₂ m r₁ + r₁ r₂`. The first three terms are multiples of `m`. So `a · b` and `r₁ r₂` differ by a multiple of `m`, which means they have the same remainder. That is the claim.

*Consequence for programs.* A long chain such as `a · b · c · d` can be reduced after each product: the remainder at every step is the remainder of the true running product, so the final value is right and no intermediate exceeds `(m - 1)²`.

*Why a sum of two residues is safe in `int` for `10⁹ + 7`.* Each is at most `10⁹ + 6`, so the sum is at most `2 · 10⁹ + 12`, which is below `2³¹ - 1 = 2,147,483,647`.

**Check on the tiny example.** With `m = 7`, `a = 17`, `b = 40`: `r₁ = 3`, `r₂ = 5`, `r₁ r₂ = 15`, `15 mod 7 = 1`, and the true `680 mod 7 = 1`.

### What it costs

Each reduced operation costs one hardware division, about the same as a few additions. A loop of ten million additions or multiplications with `%` in it runs in a fraction of a second. The memory is one number per value. Compare this with exact arithmetic on a number of five million digits, where a single multiplication takes far longer than a whole contest allows.

### Example problem E1: the sum of pairwise products

> **Problem.** You are given `n` integers `a_i`. Print the sum of `a_i · a_j` over all pairs `i < j`, modulo `1 000 000 007`.
>
> Limits: `1 <= n <= 2 · 10^5`, `0 <= a_i <= 10^18`.
>
> Sample input: `4` and `1 2 3 4`. Sample output: `35`.

The pairs of the sample: `2 + 3 + 4 + 6 + 8 + 12 = 35`.

**Plan.**
1. **Idea.** Walk left to right. Keep `seen`, the sum of all earlier numbers. A new number `a` pairs with every earlier one, which adds `a · seen` to the answer.
2. **Reduce everything.** Each `a_i` can be `10¹⁸`, so reduce it first. Then reduce `seen` and the answer after every step.
3. **Output.** The answer, a number from 0 to `10⁹ + 6`.

{{code: NT-03/pairprod.teach.cpp region=solve}}

Without the reductions the answer could reach about `(2 · 10⁵)² / 2 pairs times 10³⁶ per pair, about 2 · 10⁴⁶`. That is far beyond any built-in type, even `__int128`.

The program was compared with a brute-force program that adds all products in 128-bit arithmetic and reduces once at the end. The 1,000 random inputs have 1 to 8 numbers in four styles: single digits, values right around `10⁹ + 7`, values up to `10¹⁸`, and a mix of numbers close to `10¹⁸` with tiny ones. The hand-made inputs include a single number (the answer is 0), two zeros, two copies of the modulus, three copies of `10¹⁸`, the sample `1 2 3 4`, the five numbers `999999999 ... 1000000008` that straddle the modulus, six numbers with one non-zero entry, and the pair `10¹⁸`, `10¹⁸ - 1`.

**Cost.** `O(n)` time and `O(n)` memory, or `O(1)` memory if you read the numbers one at a time.

**Contest version.** The sum over pairs equals `((Σ a)² - Σ a²) / 2`. Computing all the sums modulo `p` and then dividing by 2 needs the inverse of 2, which is `500000004`, since `2 · 500000004 = 1,000,000,008 ≡ 1`. This short cut is a preview of [[NT-03.06]].

{{code: NT-03/pairprod.contest.cpp region=snippet}}

The subtraction `sum * sum - squares` can be negative, so the code reduces, adds `MOD`, and reduces again before the final multiplication.

### Example problem E2: factorial remainders

> **Problem.** You are given a modulus `M` and `Q` queries. Each query is a number `n`. Print `n! mod M`.
>
> Limits: `1 <= M <= 10^9` (not necessarily prime), `1 <= Q <= 10^5`, `0 <= n <= 10^6`.
>
> Sample input: `7` and `3`, then `5`, `6` and `7`. Sample output: `1`, `6` and `0`.

The sample: `5! = 120 = 17 · 7 + 1`, `6! = 720 = 102 · 7 + 6`, and `7! = 5040 = 720 · 7`, which is 0 modulo 7.

**Plan.**
1. **Table.** Build `table[i] = i! mod M` for `i` up to the largest `n`, one product at a time.
2. **Start value.** `0! = 1`, but written as `1 % M`: for `M = 1` every remainder is 0.
3. **Answer.** Look up each query.

{{code: NT-03/factrem.teach.cpp region=solve}}

Once `i` reaches a multiple of a prime factor of `M`, the table can become 0 and stay 0. For a prime `M` this happens exactly at `i = M`. That is why asking for `n!` modulo a prime is only interesting for `n < M`.

The program was compared with a brute-force program that computes `n!` exactly in 128-bit arithmetic for `n ≤ 30` and reduces once. The 1,000 random inputs have 1 to 6 queries, with a modulus from 1 to 12, `10⁹ + 7`, `998244353` or a random value up to `10⁹`, and `n` from 0 to 30. The hand-made inputs include `M = 1`, the sample `7` with `n = 6, 7, 8, 20`, `10⁹ + 7` with `n = 0, 1, 20, 30`, `998244353` with `n = 2, 13, 30`, `M = 10⁹` with `n = 10, 14, 15`, `M = 13` with `n = 12, 13, 14, 30` and `M = 2`.

**Cost.** `O(max n + Q)`, memory `O(max n)`.

**Contest version.** Answer the queries offline in sorted order with one running product. Memory is `O(Q)` and the loop stops early when the product becomes 0.

{{code: NT-03/factrem.contest.cpp region=snippet}}

### Where the picture breaks

- **A stair has a bottom.** The remainders `0` to `m - 1` are a stair you can walk both ways. But program values like `-1 % m` live below step 0 in C++. You must lift them back by adding `m`.
- **The stair forgets which turn you are on.** That is the point, but it also means you cannot compare two climbers. Never ask "is `a` larger than `b`" about remainders.
- **Steps are whole numbers.** The picture suggests that division is "climbing down". Climbing down by 3 steps is subtraction. Dividing by 3 needs another idea.
- **One stair, one modulus.** The picture has seven steps to a turn. In a program you can mix moduli only by being very careful: results modulo 7 and modulo 11 live on different stairs.

### Mistakes and misconceptions

> [!watch] Reducing only at the end
> The expression `a * b * c % MOD` multiplies first and reduces after. Two residues give `10¹⁸`; the third factor pushes it past the limit of `long long`, with no warning. Reduce after every product: `a * b % MOD * c % MOD`.

> [!watch] A negative remainder
> In C++ `-7 % 5` is `-2`. If a value can be negative, add the modulus and reduce again. An answer printed as `-3` is wrong; the judge expects `MOD - 3`.

> [!watch] Using `int` for the product
> `int a = 1000000006, b = 1000000006; a * b % MOD` overflows before `%` runs. Store residues in `long long`, or cast one factor before the multiplication.

> [!watch] Comparing reduced values
> `max(a % MOD, b % MOD)` is not the remainder of `max(a, b)`. The remainder throws the size away. Use the remainder only for the printed result of `+`, `-` and `·`.

> [!watch] Reading the input without reducing
> If the input numbers go up to `10¹⁸`, even the first product `a_i · seen` overflows. Reduce each input at once: `x %= MOD` right after reading.

> [!watch] Forgetting 0! and the modulus 1
> `0! = 1`, but modulo 1 everything is 0. Initialise the table with `1 % M`, not with `1`.

> [!watch] A zero that is not zero
> A remainder of 0 means the true count is a multiple of the modulus, not that no solution exists. A count of exactly `10⁹ + 7` solutions prints `0`.

### Check yourself

**1. Predict.**
What is `(123456789 · 987654321) mod 10`, and do you need the whole product?

<details class="answer">
<summary>Show answer</summary>

Only the last digits matter. `123456789 mod 10 = 9` and `987654321 mod 10 = 1`, so the product modulo 10 is `9 · 1 = 9`.

</details>

**2. Find the bug.**
A program reads `a`, `b`, `c` up to `10⁹` and prints `a * b * c % 1000000007` with all three as `long long`. For `a = b = c = 10⁹` what goes wrong?

<details class="answer">
<summary>Show answer</summary>

`a * b` is `10¹⁸`, which still fits, but multiplying by `c` gives `10²⁷`, which overflows `long long` (limit `9.2 · 10¹⁸`). Signed overflow makes the behaviour undefined. Reduce the first product while it still fits. Write `a * b % MOD * c % MOD`.

</details>

**3. Another bug.**
A program prints `(x - y) % MOD` where `x = 3` and `y = 5`, both already below `MOD`. What does it print, and what should it print?

<details class="answer">
<summary>Show answer</summary>

It prints `-2`. The correct output is `MOD - 2 = 1000000005`. The fix is `(x - y + MOD) % MOD`.

</details>

**4. Count by hand.**
Compute `6! mod 7` using only remainders after each product.

<details class="answer">
<summary>Show answer</summary>

`1 · 2 = 2`, `2 · 3 = 6`, `6 · 4 = 24` and `24 mod 7 = 3`, `3 · 5 = 15` and `15 mod 7 = 1`, `1 · 6 = 6`. So `6! mod 7 = 6`, which equals `-1 mod 7`. (This pattern holds for every prime: `(p - 1)! ≡ -1`.)

</details>

**5. Choose the type.**
For the modulus `998244353`, what is the smallest standard type that holds a sum of two residues, and one that holds a product?

<details class="answer">
<summary>Show answer</summary>

A sum is below `2 · 998244353 = 1,996,488,706`, which fits in a signed 32-bit `int`. A product is below `9.97 · 10¹⁷`, which needs a 64-bit type such as `long long`.

</details>

**6. Does it matter?**
The statement says "print the answer modulo `10⁹ + 7`". Your program, working in exact arithmetic, finds the answer `1,000,000,014`. What do you print?

<details class="answer">
<summary>Show answer</summary>

`1,000,000,014 = 1 · 1,000,000,007 + 7`, so print `7`. A common mistake is to print the exact value because "it is only a little over the limit".

</details>

### Variants and extensions

- **Other moduli.** Some problems use `10⁹ + 9` or `10⁹ + 123`, or a modulus that is not prime. Division is then harder ([[NT-03.06]]), but addition, subtraction and multiplication work in the same way.
- **The first digits or the last digits.** The last `k` digits of a number are its remainder modulo `10ᵏ`. The first digits need logarithms, not remainders.
- **Several moduli at once.** Computing a count modulo two different primes and combining the results recovers the count modulo their product (the Chinese remainder theorem, [[NT-04]]).
- **Hashing.** A polynomial hash of a string is a number computed modulo a large prime, using the same rules.
- **Checking a solution.** If your program and a trusted slow one agree modulo two different primes, they almost certainly agree exactly.

### What to practise next

- **Drill 1:** write `n! mod M` for `n` up to `20` with a modulus of 1000, and find the first `n` at which the result becomes 0.
- **Drill 2:** compute `(1 + 2 + ... + n) mod 1000000007` for `n = 10¹²`, without a loop, using the formula `n(n + 1)/2`. Careful: the division by 2 must be done before or after the reduction.
- **Drill 3:** read the statements of three past problems and underline the sentence that asks for a remainder. Note whether the modulus is prime.

### Quick recap

- A remainder is the position on a repeating stair: it keeps the answer small and forgets the size.
- `+`, `-` and `·` commute with taking remainders, so reduce after every operation.
- `10⁹ + 7` and `998244353` are primes below `2³⁰`: a sum fits in `int`, a product fits in `long long`, and every non-zero residue can be inverted.
- In C++ the remainder of a negative number is negative: add the modulus and reduce again.
- Never compare, divide or take roots of reduced values; use them only as the last step.
- Reduce the input numbers at once, and initialise with `1 % M` when `M` can be 1.

---
id: MTH-01.01
title: "Divisibility"
level: L1
hard: false
prereqs: [CON-01]
cues: ["divisibility", "divides", "divisor", "factor", "multiple", "n % d == 0", "count multiples", "divisibility rules", "digit sum"]
---

### The question behind a hundred problems

Many problems hide one small question: does this number split evenly? A teacher has `n` pupils and wants teams of `d`. A shop packs sweets into boxes of 12 and wants no loose sweets. A calendar problem asks which days are multiples of 7. A statement says "every third lamp is red". Each time, the real task is the same. You need to know whether `d` goes into `n` with nothing left over.

Maths calls this **divisibility**. We say `d` divides `n`, and write `d | n`, when `n = d · q` for some whole number `q`. For example `3 | 12`, because `12 = 3 · 4`. We also say `12` is a multiple of `3`, and that `3` is a divisor (or factor) of `12`. These words all describe one fact seen from different sides.

This section gives you that fact as a tool. You will learn the one-line test, the cases where the line breaks, a handful of rules that let you reason without a loop, and a way to count multiples in a range in constant time. Later sections ([[MTH-01.04]] on primes, [[MTH-01.05]] on divisors, [[MTH-01.06]] on gcd) all stand on it.

> [!picture]
> **Everyday picture: dealing a pack of cards into equal piles.** You hold `n` cards and deal them into piles of `d`. If the last pile comes out the same size as the others and your hand is empty, then `d` divides `n`. If a few cards stay in your hand, they are the remainder.
>
> | Dealing cards | Maths and C++ |
> |---|---|
> | Number of cards in your hand | `n` |
> | Size of each pile | `d` |
> | Number of full piles | `n / d` (whole-number division) |
> | Cards left in your hand | `n % d` |
> | Hand empty, nothing left over | `n % d == 0`, so d divides n |
> | A table of piles that all look the same | `n = d · q`: the pile count `q` is also a divisor |

![Twelve cards dealt into three piles of four leave nothing over, while thirteen cards leave one card in the hand](img/divisibility.svg)

### Where the picture breaks

A card dealer can always pick a pile size. In code, `d` might be `0`, and then there is no dealing at all. The computer does not leave the cards in your hand. It stops the program with a division-by-zero error.

The picture also hides negative numbers. Nobody deals minus twelve cards. C++ happily computes `-12 % 4`, and the answer `0` is correct. Negative numbers with a non-zero remainder behave in surprising ways, and [[MTH-01.02]] is about exactly that.

Finally, a real dealer stops when the cards run out. A program that tests divisibility in a loop keeps going until you stop it, so the cost of the test matters. We will see below that `%` costs one step, while counting piles one by one can cost millions.

### The idea in plain words

Look at the remainder. If you divide `n` by `d` and the remainder is zero, then `d` divides `n`. If the remainder is anything else, it does not.

That is the whole test. Everything else in this section is about using it safely and quickly, plus a few facts that help you skip the test completely.

### The precise version

Let `n` and `d` be integers. We say that `d` divides `n` when there is an integer `q` with `n = d · q`.

1. If `d ≠ 0`, then `d | n` exactly when `n % d == 0` in C++.
2. Every integer divides `0`, because `0 = d · 0`.
3. Zero divides only zero. Never compute `n % 0`: it is undefined behaviour, and on most machines it crashes the program.
4. `1 | n` and `n | n` for every `n`.
5. If `d | n` and `n > 0`, then `d ≤ n` (taking positive `d`). So a positive number has only finitely many divisors, all between `1` and `n`.
6. Signs do not matter: `d | n` exactly when `-d | n`. Contest statements nearly always mean positive divisors.

### A tiny example by hand

Take `n = 24` and test the candidates `d = 1, 2, 3, 4, 5, 6, 7, 8`.

| `d` | `24 % d` | Divides? |
|---:|---:|:---:|
| 1 | 0 | yes |
| 2 | 0 | yes |
| 3 | 0 | yes |
| 4 | 0 | yes |
| 5 | 4 | no |
| 6 | 0 | yes |
| 7 | 3 | no |
| 8 | 0 | yes |

The divisors of `24` below `9` are `1, 2, 3, 4, 6, 8`. The partners `24, 12, 8, 6, 4, 3` appear too, because `24 / 3 = 8` and `24 / 4 = 6`. Divisors come in pairs. This habit pays off in [[MTH-01.05]].

### The check in code

Here is the test as a small function. It guards the `d = 0` case, so a bad call returns an answer instead of crashing.

{{code: MTH-01/snippets.cpp region=is-divisor}}

A name warning: do not call your own helper `divides` while you write `using namespace std;`. The standard library already has a class template called `std::divides`, and the compiler will report that the name is ambiguous. That is why the helper is called `isDivisor`.

There are other ways to ask the same question. All three below give the same answers for non-negative `n` and positive `d`, and the assertion block in the test file checks this for every `n` up to 60 and every `d` up to 12.

{{code: MTH-01/snippets.cpp region=divisible-by-three-ways}}

The first one is the one you will write in contests. The second works because `n / d * d` rebuilds `n` only when nothing was dropped by the division. The third is the dealing picture made literal. It is correct but slow: it takes about `n / d` steps for a test the first one finishes in one.

> [!why]
> **Why the remainder test works.** Division with remainder says that for any integer `n` and positive `d` there are unique integers `q` and `r` with `n = d · q + r` and `0 ≤ r < d`. Suppose `r = 0`. Then `n = d · q`, which is the definition of `d | n`. Now suppose `d | n`, so `n = d · k` for some `k`. Then `n = d · k + 0` is a division with remainder `0` and `0 ≤ 0 < d`. Because the pair `(q, r)` is unique, `r` must be `0`. So `d | n` holds exactly when the remainder is `0`. You can check this on `n = 24, d = 8`: `24 = 8 · 3 + 0`.

### Facts that save you a loop

These rules look small. In a contest they save you from writing code at all.

- **Multiples of multiples.** If `a | b` and `b | c`, then `a | c`. Example: `3 | 12` and `12 | 60`, so `3 | 60`.
- **Sums and differences.** If `d | a` and `d | b`, then `d | (a + b)` and `d | (a − b)`. Proof: `a = d·x` and `b = d·y`, so `a + b = d·(x + y)`.
- **Scaling.** If `d | a`, then `d | (a · k)` for any integer `k`.
- **The converse needs care.** If `d | (a + b)` and `d | a`, then `d | b`. But from `d | (a · b)` you cannot conclude `d | a` or `d | b`. Take `d = 6, a = 2, b = 3`: `6 | 6`, yet `6` divides neither `2` nor `3`. (When `d` is prime the conclusion does hold. That is a story for [[MTH-01.04]].)
- **Trailing-digit rules.** A number is divisible by `2`, `5`, or `10` when its last digit is even, `0 or 5`, or `0`. It is divisible by `4` when its last two digits are. This works because `100` is a multiple of `4`, so only the last two digits matter.
- **Digit-sum rules.** A number is divisible by `3` (or `9`) exactly when its digit sum is. The reason: every power of ten, `10`, `100`, `1000`, leaves remainder `1` when divided by `9` or by `3`. So a number leaves the same remainder as its digit sum.

The digit-sum rule is not a party trick. It lets you test a number with a million digits that is stored as a `std::string`, where `%` on a built-in integer type is out of reach.

{{code: MTH-01/snippets.cpp region=digit-rules}}

### Counting multiples without a loop

How many numbers between `1` and `n` are divisible by `d`? They are `d, 2d, 3d, …, kd` where `k` is the biggest number with `k · d ≤ n`. That `k` is exactly `n / d` in integer division. No loop needed.

For a range `[lo, hi]` with `lo ≥ 1`, count the multiples up to `hi`, then take away the multiples below `lo`, which are the multiples up to `lo − 1`.

{{code: MTH-01/snippets.cpp region=count-multiples}}

Take care with the `lo − 1`. If you write `lo / d` instead, you drop `lo` itself when `lo` is a multiple of `d`, and your count comes out one short. The range test `[10, 30]` with `d = 5` shows it: `30/5 − 9/5 = 6 − 1 = 5` is right (10, 15, 20, 25, 30), while `30/5 − 10/5 = 4` loses the number 10.

### Worked example 1: multiples of 6 up to 30

List the numbers `1..30` divisible by `6`: `6, 12, 18, 24, 30`. That is `5` numbers. The formula gives `30 / 6 = 5`. They match.

Now ask for multiples of `7` up to `100`. The formula says `100 / 7 = 14`, because `7 · 14 = 98 ≤ 100` and `7 · 15 = 105 > 100`. If you list them you get `7, 14, 21, …, 98`. The last one is `98`, and `98 / 7 = 14` confirms it.

### Worked example 2: a range that starts inside

How many numbers in `[17, 100]` are divisible by `4`?

1. Multiples of `4` up to `100`: `100 / 4 = 25`.
2. Multiples of `4` up to `16` (that is `lo − 1`): `16 / 4 = 4`.
3. The difference: `25 − 4 = 21`.

Check by listing. The first multiple of `4` in the range is `20`, the last is `100`. They are spaced by `4`, so there are `(100 − 20) / 4 + 1 = 21` of them. Both ways agree.

### Example problem: splitting a huge number

A statement gives you a positive integer `N` with up to `100000` digits and asks whether it is divisible by `3`. You cannot read it into `long long`. Read it as a `std::string` and add up the digits. If the total is divisible by `3`, so is `N`.

Run the idea on `N = 98765`. The digit sum is `9 + 8 + 7 + 6 + 5 = 35`, and `35 % 3 = 2`, so `98765` is not divisible by `3`. Check with plain division: `98765 = 3 · 32921 + 2`. The rule gave the same remainder, which is no accident: the digit sum has the same remainder as the number whenever the modulus is `3` or `9`.

A bonus fact for `9`: the digit sum has the same remainder as the number, not only the same "divisible or not" answer. That is why "casting out nines" was once used to check arithmetic by hand.

### What it costs

One `%` is a constant-time operation. The counting formulas are constant time too. Divisibility of a string by `3` takes one pass over the digits, so `O(L)` for `L` digits. Everything uses `long long` for `n` unless the statement promises small values. Remember that `d` and `n` must have compatible types, or the compiler converts the smaller one silently.

### Common mistakes

> [!watch]
> **Dividing by zero.** Symptom: the program crashes with a runtime error on a test where `d = 0`, or prints nothing. Cause: `n % 0` is undefined behaviour. Fix: check `d != 0` before the `%`, or read the constraints to confirm `d ≥ 1`.

> [!watch]
> **Using integer division for a real division.** Symptom: `7 / 2` gives `3`, and a check such as `n / d == (double)n / d` is silently wrong. Cause: both operands are integers. Fix: use `n % d == 0` for the test, and leave `/` for the quotient.

> [!watch]
> **Writing** `lo / d` **instead of** `(lo − 1) / d`. Symptom: the count of multiples in `[lo, hi]` is one short whenever `lo` is itself a multiple. Cause: `lo / d` counts multiples up to and including `lo`, then removes `lo`. Fix: subtract the multiples strictly below `lo`.

> [!watch]
> **Checking only the last digit for** `4`. Symptom: `14` is wrongly called divisible by `4` because its last digit `4` looks right. Cause: the rule for `4` needs the last two digits (`14 % 4 = 2`). The one-digit rule belongs to `2`, `5` and `10`. Fix: use `n % 4`, or the last two digits.

> [!watch]
> **Naming a helper** `divides` **with** `using namespace std;`. Symptom: "reference to `divides` is ambiguous" at the first call. Cause: `std::divides` is a library class template. Fix: pick another name, such as `isDivisor`, or drop `using namespace std;` for that helper.

> [!watch]
> **Concluding** `d | a` **or** `d | b` **from** `d | a·b`. Symptom: a proof or a greedy argument that fails on `d = 6, a = 2, b = 3`. Cause: the claim only holds when `d` is prime. Fix: use the claim only after you have shown `d` is prime.

> [!watch] **Testing the digit sum of only the last part.** Symptom: `1005` is said not to be divisible by `3`, because `5` is not. Cause: the last digit decides for `2`, `5` and `10` only. For `3` and `9` every digit counts: `1 + 0 + 0 + 5 = 6`, which is divisible by `3`. Fix: use the last digits for `2, 4, 5, 8, 10`, and the digit sum for `3` and `9`.


### A bigger example: the crate packer

A warehouse has `n` items and `q` crate sizes `d₁ … d_q`. For each size, print how many full crates you can fill and how many items stay loose. For example `n = 100` and sizes `7, 10, 33` give `14 full, 2 loose`, `10 full, 0 loose`, and `3 full, 1 loose`.

The whole solution is one line per size: `n / d` and `n % d`. The interesting part is the edge cases. A size of `1` leaves nothing loose. A size larger than `n` fills `0` crates and leaves `n` loose. And a size of `0` has no meaning, so you would check the constraints first. A solid habit is to test the three extremes before you submit: `d = 1`, `d = n`, `d = n + 1`.

### Check yourself

1. **Q1:** Is `0` divisible by `7`? Is `7` divisible by `0`?

<details class="answer">
<summary>Show answer</summary>

`0` is divisible by `7`, because `0 = 7 · 0`. `7` is not divisible by `0`, and in code `7 % 0` is undefined behaviour, so you must never evaluate it.

</details>

2. **Q2:** How many numbers in `1..1000` are divisible by `12`?

<details class="answer">
<summary>Show answer</summary>

`1000 / 12 = 83`, because `12 · 83 = 996` and `12 · 84 = 1008`.

</details>

3. **Q3:** How many numbers in `[50, 200]` are divisible by `9`?

<details class="answer">
<summary>Show answer</summary>

`200 / 9 − 49 / 9 = 22 − 5 = 17`. The multiples run from `54` to `198`.

</details>

4. **Q4:** Is `123456789123456789` divisible by `9`? Use a rule rather than a calculator.

<details class="answer">
<summary>Show answer</summary>

The digits `1` to `9` sum to `45`, and it appears twice, so the digit sum is `90`. Since `90` is divisible by `9`, so is the number.

</details>

5. **Q5:** If `5 | a` and `5 | b`, which of `a + b`, `a − b`, `a · b` and `a / b` must be divisible by `5`?

<details class="answer">
<summary>Show answer</summary>

The sum, the difference and the product. The quotient `a / b` need not be a whole number, and even when it is, nothing says that `5` divides it (take `a = b = 5`, so `a / b = 1`).

</details>

6. **Q6:** A number is divisible by `4` and by `6`. Must it be divisible by `24`?

<details class="answer">
<summary>Answer</summary>

No. `12` is divisible by both, but not by `24`. The two share the factor `2`, so their product counts it twice. What you may conclude is divisibility by `lcm(4, 6) = 12`.

</details>

### Variants and extensions

- **Divisible by** `d` **and by** `e`. If `d` and `e` share no factor other than `1`, then divisibility by both means divisibility by `d · e`. Divisible by `4` and `6` does not mean divisible by `24`; it means divisible by their least common multiple, `12`. [[MTH-01.06]] explains why.
- **Big numbers by any modulus.** Read digits one at a time and keep only the remainder: `r = (r · 10 + digit) % m`. This works for any `m` that fits in `long long` (when `r · 10` stays below the type's limit) and builds on the remainder rules of [[MTH-01.02]].
- **The smallest multiple at or above** `x`. It is `(x + d − 1) / d · d` for `x ≥ 0`, the same ceiling trick you saw in [[LNG-05]].
- **Divisibility and loops.** Every "every k-th" loop (`for (i = 0; i < n; i += k)`) visits exactly the multiples of `k`. Choose a modulus test or a step according to what is easier to read.

### What to practise next

- **Drill 1:** read `n` and `q` queries `d`. Print `yes` or `no` for whether `d` divides `n`.
- **Drill 2:** count the numbers in `[l, r]` divisible by `k`, with `l, r, k` up to `10^18`.
- **Drill 3:** read a 100,000-digit number as a string. Print whether it is divisible by `3`, by `9`, and by `4`.
- **Try online:** `AtCoder ABC 347 A — Divisible` and `AtCoder ABC 102 A — Multiple of 2 and N` (both linked in the Practice panel).

### Quick recap

- `d | n` means `n = d · q`; in code, `n % d == 0` for `d ≠ 0`.
- Never compute `% 0`. Zero divides only zero.
- For positive d and `1 ≤ lo ≤ hi`, count multiples with `hi / d - (lo - 1) / d`. If the interval crosses zero, use mathematical floor division. For example, from −3 through 3 the multiples of 2 are −2, 0 and 2. The count is 3.
- If `d` divides two numbers, it divides their sum and difference.
- Digit sums decide divisibility by `3` and `9`, even for numbers too big for any integer type.

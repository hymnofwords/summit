---
id: LNG-16.03
title: "Factorial/Fibonacci/power"
level: L1
hard: false
prereqs: [LNG-16.02]
cues: ["factorial", "Fibonacci", "fast power", "exponentiation by squaring", "modular power", "exponential calls", "memoisation", "overflow of factorial", "stairs", "halving the exponent", "repeated subproblems"]
---

### Three classic recursions, three different lessons

Three small functions turn up in nearly every book on recursion: the factorial, the Fibonacci numbers, and the power. They look alike. Each has a base case, and each has a recursive case that rests on smaller inputs. But they behave very differently when you run them, and the differences are exactly what a contest programmer needs to know.

- The **factorial** is a clean chain. It is as simple as recursion gets, and it teaches the limits of the number types.
- The **Fibonacci** numbers, written in the most direct recursive way, make a program that would run for thousands of years for `n = 100`. The reason is a lesson in itself.
- The **power**, written with a clever halving, turns a billion steps into thirty.

> [!picture]
> **Everyday picture: a kitchen that keeps no leftovers.** A restaurant sells dishes. Every dish needs a stock, and some stocks need other stocks. A lazy kitchen cooks the stock from scratch for every dish that needs it, even if the same stock was cooked a minute ago. A careful kitchen writes the stock on a board when it is ready and reads the board first. For a short menu, nobody notices the difference. For a menu where each stock uses two other stocks, which in turn use two more, the lazy kitchen cooks the same stock thousands of times.
>
> | In the kitchen | In C++ |
> |---|---|
> | A dish that needs a stock | a call that needs a smaller answer |
> | The same stock needed by several dishes | the same call made again and again |
> | Cooking it again each time | plain recursion |
> | The board with finished stocks | a table of answers, called a **memo** |
> | "Is it on the board?" | `if (memo[n] != -1) return memo[n];` |
> | A kitchen that needs only half of each stock | halving the exponent |

![All 15 calls made by plain fib(5); fib(3) appears twice and fib(2) three times](img/fibtree.svg)

### The idea in plain words

The factorial `n!` is the product `1 · 2 · … · n`. Written recursively: `n! = n · (n − 1)!`, and `0! = 1! = 1`. One call per level, a chain.

The Fibonacci numbers are `0, 1, 1, 2, 3, 5, 8, 13, …`, where each number is the sum of the two before it. Written recursively: `F(n) = F(n − 1) + F(n − 2)`, with `F(0) = 0` and `F(1) = 1`. Two calls per level, a tree.

The power `a^e` is `a` multiplied by itself `e` times. The direct recursion is `a^e = a · a^(e−1)`. The clever recursion is `a^e = (a^(e/2))²`, and one extra `a` when `e` is odd.

### The precise version: factorial

{{code: LNG-16/snippets.cpp region=factorial}}

For `n = 4`, the product builds up as `4 · 3 · 2 · 1 = 24` on the way up, as the trace in [[LNG-16.02]] showed. The base case is `n <= 1`, which covers both `0!` and `1!`.

What can go wrong is not the recursion but the numbers. The factorial grows fast. A `long long` holds values up to about `9.2 · 10^18`. This program prints the factorials around the limit, using a wider type:

{{code: LNG-16/fact-limit.cpp}}

{{code: LNG-16/fact-limit.run.md}}

`20!` fits. `21!` does not. In a contest, if the answer needs `n!` for larger `n`, the statement will ask for the result modulo some number. Then you take `% m` after every multiplication.

### The precise version: Fibonacci, the plain way

{{code: LNG-16/snippets.cpp region=fib-naive}}

This is a direct copy of the definition, and it is correct. It is also very slow. The program below counts how many calls it makes, next to the count for a version that remembers answers:

{{code: LNG-16/calls.cpp}}

{{trace: LNG-16/calls.trace.md}}

The numbers in the third column grow by a factor of about `1.6` for each step of `n`. For `n = 40` there are over 330 million calls. A fast machine still does them in about a tenth of a second. Each step of `n` multiplies the time by `1.6`: `n = 45` takes about a second on this machine, and `n = 50` about thirteen. For `n = 50` there would be 40 billion calls, and for `n = 100` there are too many to ever finish. The picture at the top shows why. To compute `f(5)`, the plain version computes `f(3)` twice, `f(2)` three times, and so on. Each repeated call repeats all the calls below it.

The number of calls follows a clean law: `calls(n) = 2 · F(n + 1) − 1`. For `n = 10` this gives `2 · 89 − 1 = 177`, which is what the table shows. So the cost of the plain recursion is of the same size as the answer itself, about `1.6^n`. A recursion that makes the same call many times is called one with **overlapping subproblems**.

### The fix: remember the answers

The cure is the kitchen board. Before computing `F(n)`, look it up. After computing it, store it.

{{code: LNG-16/snippets.cpp region=fib-memo}}

The vector `memo` starts with `-1` in every place, which means "not known yet". The first time a value is needed, the function computes it and writes it down. Every later request is answered at once, with no new calls below it. The last column of the table shows the effect: for `n = 40`, only `79` calls, about `2n`. Each `F(k)` is computed once, and each computation makes two calls, which return at once or compute something new.

This idea has a name: **memoisation**. It is the first step to dynamic programming, which gets its own set of topics later. The recursion stays as it was, and a table of answers is added on the side.

There is also a version without recursion. Since `F(n)` needs only `F(n − 1)` and `F(n − 2)`, keep two variables and move forward:

{{code: LNG-16/snippets.cpp region=fib-loop}}

It uses `O(n)` time and `O(1)` memory. Both versions of the fix are fine. Choose the loop when the order of the work is clear, and memoisation when the recursion is the natural way to say it.

### The precise version: power

Suppose you need `a^e mod m` with `e` up to `10^18`. The plain recursion `a · a^(e−1)` needs `e` calls. For `e = 10^18` this is impossible, and even `10^6` levels would break the stack. The idea of halving works much better:

- If `e` is even, `a^e = (a^(e/2))²`.
- If `e` is odd, `a^e = (a^(e/2))² · a`, where `e/2` is rounded down.

{{code: LNG-16/snippets.cpp region=power-fast}}

Each call halves `e`, so there are about `log₂ e` calls. Each call makes only **one** recursive call, and the result is stored in `half` and used twice. Writing `powMod(a, e/2, m) * powMod(a, e/2, m)` would make two calls and bring back the exponential blow-up. The table shows the count:

{{trace: LNG-16/power-calls.trace.md}}

For `e = 10^18`, the halving version makes 61 calls, and the step-by-step version would make `10^18 + 1`.

Let us check `a^10` by hand, with `a = 2`. `e = 10` is even, so `2^10 = (2^5)²`. `e = 5` is odd, so `2^5 = (2^2)² · 2`. `e = 2` gives `(2^1)²`. `e = 1` gives `(2^0)² · 2`, and `e = 0` returns `1`. Going up: `2^1 = 1 · 1 · 2 = 2`, `2^2 = 4`, `2^5 = 4 · 4 · 2 = 32`, `2^10 = 32 · 32 = 1024`. Correct.

Two details protect the answer from overflow. The product `half * half` is below `m²`, which is at most `10^18` when `m ≤ 10^9`. That fits in a `long long`. Also `% m` is taken after every multiplication, so no number ever exceeds `m`.

The base case returns `1 % m`, not `1`. The difference only matters for `m = 1`, where every number is `0` modulo `1`, including `a^0`.

> [!why]
> **Why halving is correct, and why it is fast.** Write `e = 2q + r`, where `r` is `0` or `1` and `q = ⌊e/2⌋`. Then `a^e = a^(2q + r) = (a^q)² · a^r`. This is an exact equation, not an approximation, so each call returns the right value if the smaller call does. Modular arithmetic respects products: `(x · y) mod m = ((x mod m) · (y mod m)) mod m`, so taking the remainder after each step gives the same result as at the end. For speed: after `k` calls the exponent is `⌊e / 2^k⌋`. It reaches `0` when `2^k > e`, which happens at `k = ⌊log₂ e⌋ + 1`. So there are at most `⌊log₂ e⌋ + 2` calls, counting the base case. For `e = 10^18`, `log₂ e ≈ 59.8`, so at most `61` calls. The table above shows exactly `61`.

For comparison, here is the one-multiplication-per-step version:

{{code: LNG-16/snippets.cpp region=power-slow}}

It is correct, and it is only usable for small `e`. It also makes a stack of depth `e`, which is a problem on its own ([[LNG-16.05]]).

### Example problem: climbing stairs

A staircase has `n` steps. You may climb one or two steps at a time. In how many different ways can you reach the top?

Think about the last move. Either it was a single step, coming from step `n − 1`, or a double step, coming from step `n − 2`. These two cases cover everything and never overlap. So `ways(n) = ways(n − 1) + ways(n − 2)`. The base cases are `ways(0) = 1` (do nothing) and `ways(1) = 1`.

This is the Fibonacci recursion with a different start: `ways(n) = F(n + 1)`. Written plainly, it has the same exponential blow-up. With the memo or the loop, it takes `O(n)` steps. For `n = 90` the answer is `4660046610375530309`, which still fits into a `long long`. For `n = 91` it does not.

This pattern, "the last move was one of a few kinds, and each kind leaves a smaller problem of the same shape", appears again and again. Counting problems often have the form of a recurrence plus a table of answers.

### What it costs

| Method | Time | Stack depth |
|---|---|---|
| Factorial, recursive | `O(n)` | `O(n)` |
| Fibonacci, plain | `≈ 1.6^n` | `O(n)` |
| Fibonacci, memoised | `O(n)` | `O(n)` |
| Fibonacci, loop | `O(n)` | none |
| Power, one step at a time | `O(e)` | `O(e)` |
| Power, halving | `O(log e)` | `O(log e)` |

The memo costs `O(n)` memory for the table. The halving power costs almost nothing.

### Where the picture breaks

A kitchen board is easy to read. A memo can cause trouble if the key does not describe everything that the answer depends on. For `F(n)` the key is `n`, which is enough. If the answer also depended on a second parameter, the table would need both, or the stored answer would be wrong for other values.

Also, the kitchen can use a stock from the board without any worry. A function that changes global data as a side effect cannot be memoised so easily, because skipping the call also skips the side effect.

### Common mistakes

> [!watch]
> **Plain recursive Fibonacci for large** `n`. Symptom: time limit exceeded, with a program that is correct on small inputs. Cause: two calls per level, with overlapping subproblems. Fix: memoise, or use a loop.

> [!watch]
> **Two calls for one value.** Symptom: the fast power is slow. Cause: `powMod(a, e/2, m) * powMod(a, e/2, m)` calls the function twice. Fix: store the half result in a variable, and use it twice.

> [!watch]
> **A product that overflows.** Symptom: wrong answers for large values, though small tests pass. Cause: `half * half` for `m` above `3 · 10^9`, or a factorial above `20!`, does not fit. Fix: check the largest possible value, take `% m` after each product, or use `__int128`.

> [!watch]
> **A wrong base for the power.** Symptom: wrong output for `m = 1`, or for `e = 0`. Cause: the base case returns `1` instead of `1 % m`. Fix: `return 1 % m;`.

> [!watch]
> **A memo filled with** `0` **where** `0` **is a valid answer.** Symptom: the function recomputes `F(0)`, or returns wrong values. Cause: `0` is both "not known" and a real value. Fix: use a value that cannot be an answer, such as `-1`.

> [!watch]
> **Forgetting the memo is shared.** Symptom: the answer for a second test is wrong. Cause: the table from the first test is still full. Fix: reset or recreate the memo for each test case ([[LNG-13.04]]).

> [!watch]
> **Forgetting the extra factor for odd exponents.** Symptom: every power comes out as 1. Cause: `half * half` is `a^4` for `e = 5`, because `5 / 2` is 2, and the missing factor `a` is lost on every odd level. The base case returns 1, and nothing else is ever multiplied in. Fix: `if (e % 2 == 1) result = result * a % m;`.

### Check yourself

1. **Q1:** What is `calls(5)` for plain `fib`, counting every call?

<details class="answer">
<summary>Show answer</summary>

`15`. By the law `2 · F(6) − 1 = 2 · 8 − 1 = 15`, and the picture shows the 15 nodes.

</details>

2. **Q2:** Why must the memo start with `-1`, not `0`?

<details class="answer">
<summary>Show answer</summary>

`F(0)` is `0`, a valid answer. A stored `0` would be taken for "not known". `-1` can never be an answer.

</details>

3. **Q3:** How many calls does `powMod` make for `e = 1000`?

<details class="answer">
<summary>Show answer</summary>

`11`. The exponents are `1000, 500, 250, 125, 62, 31, 15, 7, 3, 1, 0`, which is eleven values.

</details>

4. **Q4:** What does `powMod(5, 0, 1)` return?

<details class="answer">
<summary>Show answer</summary>

The result is 0. Exponent zero gives the multiplicative identity 1, and the function returns that value reduced modulo the supplied modulus. Here `1 % 1 = 0`. A base case that always returns 1 would fail this test.

</details>

5. **Q5:** How many ways are there to climb 4 steps with moves of 1 or 2?

<details class="answer">
<summary>Show answer</summary>

`5`: `1111`, `112`, `121`, `211` and `22`. It is `ways(4) = ways(3) + ways(2) = 3 + 2`.

</details>

6. **Q6:** With a memo, how many additions are needed for `F(50)`?

<details class="answer">
<summary>Answer</summary>

49, one for each value from `F(2)` to `F(50)`. Without the memo it would be more than 10¹⁰.

</details>

### Variants and extensions

- **Matrix power.** The same halving works for `2 × 2` matrices, which gives the `n`-th Fibonacci number in `O(log n)` ([[ALG-01]]).
- **Modular inverse.** By Fermat, `a^(p−2) mod p` is the inverse of `a` when `p` is prime, so the fast power also does modular division.
- **Fibonacci modulo** `m`. For huge `n`, take `% m` in the loop. Numbers repeat with a period, but you do not need it for small `n`.
- **Factorial of a range.** `n! / (n − k)!` as a product of `k` terms avoids the huge `n!` and fits for smaller `k`.
- **Bottom-up.** The loop for Fibonacci fills the table from small to large. It is the pattern of dynamic programming.

### What to practise next

- **Drill 1:** compute `n!` modulo `10^9 + 7` for `n` up to `10^6`, once recursively and once with a loop. Which one is safe on a small stack?
- **Drill 2:** write the memoised `ways(n)` for stairs with steps of 1, 2 or 3. What are the base cases?
- **Drill 3:** solve practice problem 01, "Staircase", and practice problem 02, "Fast power".

### Quick recap

- A factorial is a chain. `21!` already overflows a `long long`.
- Plain Fibonacci repeats its work. The calls grow like the answer, about `1.6^n`.
- Store the answers (memo) or use a loop, and the cost drops to `O(n)`.
- Halving the exponent turns `e` steps into about `log₂ e`. Make one recursive call and use the result twice.
- Take `% m` after each product, and return `1 % m` in the base case.

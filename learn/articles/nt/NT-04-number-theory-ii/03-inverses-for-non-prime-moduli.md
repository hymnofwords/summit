---
id: NT-04.03
title: "Inverses for non-prime moduli"
level: L4
hard: false
prereqs: [NT-04.01]
cues: ["modulus is not prime", "modular inverse with extended Euclid", "solve ax = b mod m", "linear congruence", "gcd not one", "Fermat does not apply", "inverse exists when coprime"]
---

> [!story] The clock that will not undo
> A clock face shows the hours 0 to 11. Each press of a button moves the hand forward 8 hours. You want the hand on 4. How many presses? Trying: 8, 4, 0, 8, 4, 0. Two presses work, and so do five, eight and eleven. Now ask for 3 instead: the hand never lands on it.
>
> With a prime modulus this never happens. Every nonzero number can be undone. With `12`, some numbers can be undone, some cannot, and some equations have several answers. This section sorts out which is which.

In [[NT-03]] you divided modulo a prime using Fermat's little theorem. Many problems use a modulus that is not prime, such as `10^9`, `1000` or a value given in the input. Fermat fails there. The extended Euclidean algorithm still works, and it also tells you when no answer exists.

### The picture: a notched wheel

> [!picture] A wheel turned a fixed step at a time
> A wheel with `m` notches turns forward `a` notches per click. After some clicks, which notches can the pointer reach? If the bite shares a factor `g` with `m`, the pointer only ever visits every `g`-th notch.
>
> | On the wheel | In the program |
> |---|---|
> | `m` notches | the modulus `m` |
> | one click of `a` notches | multiplying by `a`, one press at a time |
> | notches the pointer can visit | multiples of `g = gcd(a, m)` |
> | the target notch | the right side `b` |
> | number of click counts within one turn that land on it | `g`, or zero |

![The ten values 0 to 9 with a mark on those of the form 6x mod 10. Only 0, 2, 4, 6 and 8 are reached, each twice; odd values are never reached.](img/residues.svg)

### The idea in plain words

**An inverse of** `a` **modulo** `m` **is a number** `u` **with** `a*u = 1 (mod m)`**.** It exists exactly when `a` and `m` share no factor above 1. It is found from `a*u + m*v = 1`: reducing that line modulo `m` erases the `m*v` term.

**When they do share a factor** `g`**,** the values `a*x mod m` are all multiples of `g`. So `a*x = b (mod m)` can be solved only if `g` divides `b`. Then divide the whole congruence by `g`, including the modulus. The smaller congruence has coprime parts and exactly one answer modulo `m/g`. Lifted back to modulo `m`, that gives `g` answers, spaced `m/g` apart.

### A tiny example by hand

Take `6x = b (mod 10)`.

> [!pause] Before the table: predict
> `gcd(6, 10) = 2`. Which values of `b` can ever appear, and how many `x` in `0..9` will give each of them?

{{trace: NT-04/cong.trace.md}}

Only the even values appear, each twice. So `6x = 4 (mod 10)` has two answers, `4` and `9`, and `6x = 3 (mod 10)` has none. The two answers differ by `10/2 = 5`.

### The precise version

**To solve** `a*x = b (mod m)`**:**
1. Let `g = gcd(a, m)`. If `g` does not divide `b`, there is no solution.
2. Set `a' = a/g`, `b' = b/g`, `m' = m/g`. Now `gcd(a', m') = 1`.
3. Let `u` be the inverse of `a'` modulo `m'`.
4. The smallest solution is `x0 = b' * u mod m'`.
5. All solutions below `m` are `x0, x0 + m', ..., x0 + (g-1)m'`.

{{code: NT-04/cong.teach.cpp region=solve}}

Rules to remember:

1. **Divide the modulus too.** Dividing only `a` and `b` changes the equation.
2. **Test** `g` **divides** `b` before doing anything else.
3. `m = 1` **is a special case:** every number is `0`, so `x = 0`.
4. **Count of solutions is** `g`**,** not one, whenever they exist.
5. **Multiply in 128-bit** when `m` passes about `3 x 10^9`.

### Why it works

**In one breath.** Modulo arithmetic turns a congruence into the equation `a*x - m*y = b`, which you solved in [[NT-04.02]].

**Proof of the criterion.** `a*x = b (mod m)` means `m` divides `a*x - b`, that is, `a*x - m*y = b` for some integer `y`. That has a solution exactly when `gcd(a, m)` divides `b`.

**Proof that there are** `g` **solutions.** Dividing `a*x - m*y = b` by `g` gives `a'*x - m'*y = b'` with coprime `a', m'`. Its solutions for `x` form one class modulo `m'`. A class modulo `m'` splits into `g` classes modulo `m = g*m'`, namely `x0 + k*m'` for `k = 0..g-1`.

**Proof that the inverse is unique.** If `a*u = 1` and `a*w = 1 (mod m)`, then `u = u*(a*w) = (u*a)*w = w`.

**Check on the tiny example.** `g = 2`, `b' = 2`, `m' = 5`, and `3x = 2 (mod 5)` gives `x0 = 4`. The solutions are `4` and `9`. ✓

### What it costs

One extended Euclid, `O(log m)`. Listing all solutions costs `O(g)`, which can be as large as `m`, so print the count and the smallest unless every one is needed.

### Example problem E1: the wheel

> **Problem.** A wheel of `m` notches advances `a` notches per click. Find how many click counts in `0..m-1` leave the pointer on notch `b`, and the smallest such count.
>
> Limits: `1 ≤ m ≤ 10^18`, `0 ≤ a, b < m`.
>
> Example: `6 4 10` gives `2 4`. `6 3 10` gives `0 -1`. `7 1 10` gives `1 3`.

**Plan.** Apply the five steps.

**Testing.** The program was compared with a brute force over every `x` below `m`, for moduli up to `80`. The hand cases include `m = 1` and `a = 0`, where `g = m` and every `x` works if `b = 0`.

**Contest version.** The loop variable `s0` stays with `a` all the way, so there is no need to compute `gcd` separately.

{{code: NT-04/cong.contest.cpp region=snippet}}

So with a composite modulus always ask two questions in this order: does the gcd divide the right-hand side, and how many answers are wanted, the smallest or all of them?

E1 above prints both.

### Where the picture breaks

> [!picture] Where the wheel stops helping
> The wheel only multiplies. Other problems add something too.
>
> | The picture says | What to remember |
> |---|---|
> | the wheel starts at zero | with a start offset `c`, solve `a*x = b - c (mod m)` |
> | clicks are one value per press | powers `a^x` behave differently and belong to another method, the discrete logarithm |
> | one wheel | two moduli together need the Chinese remainder theorem, taught later |
> | every `x` is allowed | a range bound on `x` turns the answer into a count over an arithmetic progression |

### Mistakes and misconceptions

> [!watch] Using Fermat modulo a composite
> `a^(m-2) mod m` is an inverse only for prime `m`. For `a = 3`, `m = 10`, it gives `3^8 mod 10 = 1`, but `3 x 1` is `3`, not `1`. The real inverse is `7`.

> [!watch] Trusting an inverse when gcd is not 1
> For `a = 2`, `m = 4`, the loop ends with `g = 2`, and `s0` still holds a number. It is not an inverse. Check `g == 1` before using it.

> [!watch] Keeping the old modulus
> For `6x = 4 (mod 10)`, dividing to `3x = 2 (mod 10)` gives `x = 4` only. The answer `9` is lost, and in other cases a wrong `x` appears. Divide `m` too.

> [!watch] Negative coefficient left as is
> `s0` can be negative. Add the modulus after taking `%`, or later multiplications give negative remainders.

> [!watch] Dividing by g when g does not divide b
> Integer division rounds, so `3/2` becomes `1` and the program happily reports a solution to the wrong problem.

> [!watch] Assuming a*x = 0 has only x = 0
> When `g > 1` there are non-zero answers. Modulo `12`, `8 x 3 = 24 = 0`. Such numbers are called zero divisors, and they are why cancellation fails.

> [!watch] Giving one solution where all are wanted
> `6x = 4 (mod 10)` has the solutions 4 and 9. After dividing by 2, the equation `3x = 2 (mod 5)` has only 4. All others lie 5 apart, not 10. If `g` is the gcd, there are `g` solutions below `m`: go on in steps of `m/g`.

### Check yourself

**1. Predict.** How many solutions has `8x = 4 (mod 12)`, and which?

<details class="answer">
<summary>Compute g and divide everything</summary>

`g = 4` divides `4`. The small problem is `2x = 1 (mod 3)`, so `x0 = 2`. The solutions are `2, 5, 8, 11`.

</details>

**2. True or false.** Modulo `m`, you may cancel a common factor `k` from both sides of `k*p = k*q`.

<details class="answer">
<summary>When does k have an inverse?</summary>

Only when `gcd(k, m) = 1`. Modulo `4`, `2 x 1 = 2 x 3` but `1` differs from `3`.

</details>

**3. Find the bug.** A program returns `inverse(a, m)` as `s0` when the gcd is `1`, without the line `(s0 % m + m) % m`.

<details class="answer">
<summary>Run it for a = 3, m = 10</summary>

The loop ends with `s0 = -3`. The inverse is `-3 mod 10 = 7`. Returning `-3` makes later products negative.

</details>

**4. What changes if...** the modulus is a product of two primes and `a` is not divisible by either?

<details class="answer">
<summary>Look at gcd(a, m)</summary>

Then `gcd(a, m) = 1` and the inverse exists. Extended Euclid finds it, and section [[NT-04.08]] shows the power form `a^(phi(m) - 1)`.

</details>

**5. Compute by hand.** Find the inverse of `7` modulo `40`.

<details class="answer">
<summary>Solve 7u + 40v = 1</summary>

`40 = 5 x 7 + 5`, `7 = 1 x 5 + 2`, `5 = 2 x 2 + 1`. Rebuilding gives `u = -17`, so the inverse is `23`. Check: `7 x 23 = 161 = 4 x 40 + 1`.

</details>

**6. Explain it back.** Why does `gcd(a, m) > 1` forbid an inverse?

<details class="answer">
<summary>What can a*u - 1 be a multiple of?</summary>

If `d` divides both `a` and `m`, then `d` divides `a*u - m*v` for all integers. That expression would have to equal `1`, which `d > 1` does not divide.

</details>

### Worked example: a congruence with four answers

Solve `12x = 8 (mod 20)`. The gcd of `12` and `20` is `4`, and `4` divides `8`. Divide all three numbers: `3x = 2 (mod 5)`. The inverse of `3` modulo `5` is `2`, since `6 = 1`. So `x = 2 x 2 = 4 (mod 5)`. The answers below `20` are `4, 9, 14, 19`, four of them.

Check one: `12 x 9 = 108 = 5 x 20 + 8`. Now change the right side to `10`. The gcd `4` does not divide `10`, so there are no answers at all. Testing divisibility first saves you from printing a guess.

### Why the group view helps

The multiples `a*x mod m` form a small closed set: adding two of them gives another. That set is exactly all multiples of `g`, and it has `m/g` members. Since there are `m` choices for `x` and only `m/g` possible values, each value must be hit exactly `g` times. This counting argument is a second proof that a solvable congruence has `g` answers, and it shows why the answers come evenly spaced.

The invertible numbers modulo `m` deserve a name. They are those with `gcd(a, m) = 1`, and there are `phi(m)` of them. The product of two invertible numbers is invertible, with inverse equal to the product of the inverses. So within that set you may divide freely. Outside it, never divide: change the modulus by dividing the whole congruence, or keep numbers factored and track the primes of `m` on their own.

### Which method, when

| modulus | method for the inverse |
|:---|:---|
| prime, one value | extended Euclid, or `a^(m-2)` |
| composite, one value | extended Euclid |
| prime, all of `1..n` | the linear recurrence in [[NT-03]] |
| composite, many values | prefix products over the coprime values |

### Change one thing

Replace the modulus `m = 10` by the prime `11` in the wheel above. Predict how many notches are reachable. All eleven are, because `gcd(6, 11) = 1`, and each is visited exactly once per turn. That is why prime moduli are comfortable.

### Variants and extensions

- **Many inverses for one composite modulus.** Invert only the numbers coprime to `m`, or use the prefix-product trick from [[NT-03]] on those.
- **A prime power modulus** `p^k`**.** A number is invertible exactly when `p` does not divide it.
- **Systems of congruences.** The Chinese remainder theorem combines them, in a later article.
- **Invertible values form a group** of size `phi(m)`, which section [[NT-04.05]] counts.

### What to practise next

- List all solutions of `12x = 18 (mod 30)` by hand.
- Write a test that compares your inverse with a brute force for every `a` modulo `m <= 100`.
- Continue with the linear sieve.

### Quick recap

- An inverse exists exactly when `gcd(a, m) = 1`.
- Solve `a*x = b` by dividing `a, b, m` by `g`; no solution unless `g | b`.
- There are `g` solutions, spaced `m/g` apart.
- Extended Euclid finds the inverse; Fermat does not apply.

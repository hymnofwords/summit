---
id: NT-07.02
title: "Pollard's rho"
level: L7
hard: false
prereqs: [NT-07.01]
cues: ["Pollard rho", "integer factorisation", "cycle finding", "Floyd tortoise and hare", "birthday paradox", "factor 10^18"]
---

> [!story] Two hikers in the fog
> Two hikers walk round a lake in dense fog. One is twice as fast as the other. They cannot see the lake or the path. But when they meet, they know: the path is a ring, and they have been round it.
>
> We want to split `n = p·q`, a number with 18 digits. Trial division needs up to 10^9 steps. Pollard's idea from 1975: walk through numbers modulo `n` with a random-looking rule. Modulo the unknown `p`, this walk soon runs into a ring. We cannot see `p`. But we notice when two hikers meet **modulo p**, because then their difference is a multiple of `p`, and a gcd reveals it.

### The picture: a ring that is hidden inside a larger one

> [!picture] Meeting without seeing
> The visible walk goes through numbers modulo `n`. At the same time an invisible one runs modulo `p`, on a much shorter path.
>
> | At the lake | In the program |
> |---|---|
> | one step | `x → x² + c` modulo `n` |
> | the slow and the fast hiker | `x` and `y` |
> | the invisible ring | the walk modulo `p` |
> | "we have met" | `p` divides `x − y` |
> | the proof of the meeting | `gcd(|x − y|, n) > 1` |

![We never need to know p to notice the meeting](img/factor.svg)

### The idea in plain words

There are only `p` different values modulo `p`. If the steps behave like random ones, a value repeats after about `√p` steps, as with birthdays ([[PRB-03.04]]). The smallest prime factor `p` of `n` is at most `√n`. So about `n^(1/4)` steps are enough: for 10^18 about 30,000.

### A tiny example by hand

`n = 91`, the rule `x → x² + 1`, start 2.

{{trace: NT-07/factor.trace.md}}

The slow one goes from 2 to 5, the fast one from 2 over 5 to 26. The difference is 21, and `gcd(21, 91) = 7`. So `91 = 7·13`.

> [!pause] Predict first
> What do both hikers stand on, seen modulo 7?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 5 and `26 = 5`. They have met modulo 7. Modulo 13 they stand on 5 and 0, so they have not met there.
>
> </details>

### The precise version

1. If `n = 1`: finished. If `n` is prime ([[NT-07.01]]): write it down.
2. If `n` is even: factor 2.
3. Choose `c`. Let `x = y = 2`. Repeat: `x = f(x)`, `y = f(f(y))`, `g = gcd(|x − y|, n)`, until `g > 1`.
4. If `g = n`, both have met modulo all prime factors at the same time. Try the next `c`.
5. Otherwise `g` is a proper divisor. Split `g` and `n/g` further.

{{code: NT-07/factor.teach.cpp region=solve}}

Step 1 is essential. For a prime `n` the loop would run about `√n` steps and always end with `g = n`.

### Why it works

**The meeting.** The walk modulo `p` is determined by its present value. As soon as a value repeats, it runs in a ring of some length `L`. When the slow hiker is in the ring, the fast one gains one step per round and catches up after at most `L` rounds. So they meet after at most (steps to the ring) + `L` rounds.

**Why modulo p?** `f(x) = x² + c` uses only addition and multiplication. So "`x = y` modulo `p`" implies "`f(x) = f(y)` modulo `p`", although we compute modulo `n`.

**Why √p?** For a random walk among `p` values, the first repetition is expected after about `1.25·√p` steps. The rule `x² + c` is not random, but it behaves like it in practice. This is an observation, not a proof. So the method is a **heuristic** in its running time. Its results are always right.

**In one breath.** Modulo the small factor the walk closes a ring early, and the gcd shows it.

**Check on the tiny example.** One round, and 7 is found. ✓

### What it costs

About `n^(1/4)` rounds with 3 steps and one gcd each. The gcd is the expensive part: up to 60 divisions. The usual improvement: multiply the differences of about 128 rounds modulo `n` and compute **one** gcd of the product. If the result is `n`, go back to the beginning of this block and repeat it with single gcds. That is several times faster.

### Example problem E1: the prime factors

> **Problem.** Print the prime factors of `n` with repetition, in rising order.
>
> Limits in the local tests: values up to about `10^12`.
>
> Example: 1 has none; 25 gives `5 5`.

**From first reading to a plan.** One number up to 10^12: trial division up to 10^6 is enough. Many such numbers: divide by the primes up to 10^6 from a sieve. For 10^18, or for thousands of numbers of 12 digits, rho.

**Testing.** Trial division. Squares of primes, powers of two and products of two close primes are the critical cases.

{{code: NT-07/factor.contest.cpp region=snippet}}

### A longer run

`n = 8051`, the rule `x² + 1`, start 2.

| Round | `x` | `y` | difference | gcd |
|:---:|:---:|:---:|:---:|:---:|
| 1 | 5 | 26 | 21 | 1 |
| 2 | 26 | 7474 | 7448 | 1 |
| 3 | 677 | 871 | 194 | 97 |

So `8051 = 97·83`. Three rounds were enough, trial division would have needed all primes up to 83.

With the improved version, you would compute `21·7448·194` modulo 8051 and take only one gcd at the end. The product contains the factor 97, so the gcd shows it as well. If by bad luck the same block also contained a meeting modulo 83, the gcd would be 8051. Then you go back to the stored start of the block and test the three rounds one by one: the first meeting still separates the two factors.

### From the factors to everything else

With the factorisation `n = Π p_i^(e_i)` you have:

- the number of divisors `Π (e_i + 1)`, for `n ≤ 10^18` at most 103,680;
- all divisors, by multiplying the powers one prime after another;
- the sum of divisors, `φ(n)`, and whether `n` is a square;
- the order in which exponents matter modulo `n`, that is the order of an element: begin with a multiple such as `φ(n)` and divide out primes as long as the power stays 1.

> [!pause] Quick check
> How do you list all divisors of 12 from `2²·3`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Start with `{1}`. Multiply by 1, 2, 4: `{1, 2, 4}`. Then by 1 and 3: `{1, 2, 4, 3, 6, 12}`.
>
> </details>

**Counting solutions with divisors.** "How many pairs `(x, y)` satisfy `1/x + 1/y = 1/n`?" Multiply out: `(x − n)(y − n) = n²`. So there are as many pairs as `n²` has divisors: `Π (2e_i + 1)`. For `n = 12 = 2²·3` that is `5·3 = 15`. With rho this works for `n` up to 10^18, although `n²` itself fits into no 64-bit number.

### Another way in: smooth numbers

A number is **B-smooth** if all its prime factors are at most `B`. If `p − 1` is smooth for some prime factor `p` of `n`, there is a shortcut, also by Pollard. Let `M` be the product of all prime powers up to `B`. Then `p − 1` divides `M`, and `a^M = 1` modulo `p` by Fermat. So `gcd(a^M − 1, n)` contains `p`. Example: `n = 299`, `B = 4`, `M = 12`: `2^12 − 1 = 4095`, and `gcd(4095, 299) = 13`, because `13 − 1 = 12`.

For contests rho is enough. The idea matters for other reasons. The best methods for very large numbers collect smooth numbers. And it shows which primes are weak in cryptography.

### What factoring has to do with secrets: RSA

Anybody can multiply two primes with 300 digits. Nobody can split the product in a useful time. On this difference rests the RSA method:

1. Choose primes `p`, `q`. Publish `n = p·q` and a number `e` without a common factor with `φ(n) = (p − 1)(q − 1)`.
2. Keep `d` secret, with `e·d = 1` modulo `φ(n)`.
3. Encrypt a message `m` as `m^e` modulo `n`. Decrypt with `(m^e)^d = m`.

With small numbers: `p = 5, q = 11, n = 55, φ = 40, e = 3, d = 27`. The message 8 becomes `512 mod 55 = 17`, and `17^27 mod 55 = 8`. Whoever can split 55 can compute `φ` and then `d`. In contests you meet RSA with **small** numbers, and then the task is to split `n` with rho.

### Where the picture breaks

> [!picture] Where the lake differs
> The hikers meet by chance, and sometimes at two places at once.
>
> | The picture suggests | What is true |
> |---|---|
> | the ring is found quickly every time | on average; now and then it takes several times as long |
> | each meeting helps | if they meet modulo **all** factors at once, `g = n`, and you need a new rule |
> | large numbers are always hard | a small prime factor is found quickly, however large `n` is |
> | the fog hides the primes too | prime numbers must be recognised before, by another test |

### Mistakes and misconceptions

> [!watch] Running rho on a prime
> `findFactor(10^9 + 7)` searches for a divisor that does not exist. It always ends with `g = n`, tries the next constant, and so on for ever. Test with Miller–Rabin first, and return the number itself if it is prime.

> [!watch] The rule `x²` or `x² − 2`
> With `c = 0` or `c = −2` the walk has a special structure, and repetitions come too late. Use `c = 1, 2, 3, …`.

> [!watch] Subtraction without a sign
> `x − y` with unsigned numbers and `x < y` gives a huge value. Its gcd with `n` is meaningless. Take the difference the right way round.

> [!watch] Ignoring `g = n`
> For `n = 25` this happens with some constants. Whoever returns `n` as a "divisor" gets an endless recursion.

> [!watch] Multiplying the differences and overlooking a zero
> If the product becomes 0 modulo `n`, `gcd(0, n) = n`. That does not mean failure: go through the block again step by step.

> [!watch] Expecting sorted factors
> For 91 · 4 the recursion may return 7, 2, 13, 2. If you count equal neighbours to find the exponents, the two 2s are counted separately, and the number of divisors comes out as 16 instead of 12. Sort the list first.

> [!watch] Using rho for many small numbers
> A million numbers up to 10^6 are to be factorised. Rho starts a prime test and a search for each one. A table of smallest prime factors is built once in a few milliseconds, and then each number needs at most 19 divisions ([[NT-02]]).

### Check yourself

**1. Compute by hand.** `n = 35`, `x → x² + 1`, start 2. The first round?

<details class="answer">
<summary>Answer</summary>

`x = 5`, `y = 26`. `gcd(21, 35) = 7`. So `35 = 5·7`.

</details>

**2. Predict.** How many rounds are to be expected for `n = p·q` with `p ≈ 10^4` and `q ≈ 10^14`?

<details class="answer">
<summary>Answer</summary>

About `√p`, so some 100. The small factor decides.

</details>

**3. True or false.** If rho finds `g`, then `g` is prime.

<details class="answer">
<summary>Answer</summary>

False. It can be a product of several primes. So both parts are split further.

</details>

**4. Find the bug.** A program for products of 128 differences does not return to the start of the block when `g = n`, but takes a new `c`.

<details class="answer">
<summary>Answer</summary>

The result stays correct, but small `n` can fail again and again, since within 128 rounds all factors are met. For small `n` it may never end.

</details>

**5. What changes if.** you want only the **smallest** prime factor?

<details class="answer">
<summary>Answer</summary>

Find all prime factors first and then take the minimum. Rho often meets a small factor early, but there is no guarantee: it returns whichever ring closes first.

</details>

**6. Compute by hand.** The number of divisors of `2^3·3^2·7`?

<details class="answer">
<summary>Answer</summary>

`4·3·2 = 24`.

</details>

**7. Explain it back.** Why is the gcd with `n` enough, although we look for a meeting modulo `p`?

<details class="answer">
<summary>Answer</summary>

If `p` divides both `x − y` and `n`, it divides the gcd. So the gcd is larger than 1.

</details>

### Change one thing

Each `n` is known to be a product of exactly three **different** primes below 10^6. Predict whether rho is the best choice.

No. A sieve up to 10^6 and division by the 78,498 primes up to that size is at most 78,498 steps, and usually far fewer, since the smallest factor is at most the cube root. For a few numbers that is simpler. For 10^5 such numbers, rho with about 30 to 100 rounds each is much faster.

### Quick recap

- Walk with `x² + c` modulo `n`, one slow, one twice as fast.
- A meeting modulo the hidden `p` shows itself as `gcd > 1`.
- About `n^(1/4)` rounds; the running time is a heuristic, the result is not.
- First the primality test, and a new `c` when `g = n`.
- With the factors: divisors, `φ`, orders.

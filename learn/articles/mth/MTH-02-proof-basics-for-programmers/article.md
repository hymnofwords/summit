## The 60-second version

**What would make your claim false?** For “if P then Q”, look for an input where P holds and Q fails. One such input settles the question. If you cannot find one, you still need an argument covering every allowed input. In an algorithm proof, explain why each step preserves what you need, why the process stops and why the final state answers the question.

- A proposition is true or false. "P implies Q" is false in exactly one case: P true and Q false. When P is false the implication is vacuously true ([[MTH-02.01]]).
- The converse (Q implies P) and the inverse (not P implies not Q) are different claims. The **contrapositive** (not Q implies not P) is the same claim in other words ([[MTH-02.01]], [[MTH-02.02]]).
- Use `all_of` for “every” and `any_of` for “at least one”. One failure disproves a universal claim. Passing a sample proves only those cases. Checking every case can settle a claim over a finite set ([[MTH-02.01]]).
- Prove an implication by **contrapositive** when the conclusion is a negation or an "or": assume "not Q", reach "not P". Negating "or" gives "and" ([[MTH-02.02]]).
- Proof by **cases** needs two things: the cases cover everything, and the claim holds in each. Remainders give `m` cases for modulus `m` ([[MTH-02.03]]).
- Proof by **contradiction** assumes the opposite of the claim and reaches a falsehood. It suits "there is no" and "it is impossible". State exactly what is contradicted ([[MTH-02.04]]).
- **Induction**: base case, then "if P(`n`) then P(`n + 1`)". Strong induction assumes all smaller values and needs as many base cases as the step reaches back. A step that fails for one small `n` breaks the chain ([[MTH-02.05]]).
- **Well-ordering**: every non-empty set of non-negative whole numbers has a smallest element. Take the smallest counterexample, or find a shrinking whole-number measure to prove a loop stops ([[MTH-02.06]]).
- An **invariant** is true at the start and kept by every move, so it is true in every reachable state. Parity and remainders are the first candidates. A target that violates the invariant is unreachable ([[MTH-02.07]]).
- A one-paragraph proof of a loop has four lines: claim, invariant, termination measure, conclusion (invariant plus the exit condition gives the claim) ([[MTH-02.08]]).

## Use this when

**You are on Ladder days 85 to 88.** Read [[MTH-02.01]] and [[MTH-02.02]] on day 85, [[MTH-02.03]] and [[MTH-02.04]] on day 86, [[MTH-02.05]] and [[MTH-02.06]] on day 87, and [[MTH-02.07]] and [[MTH-02.08]] on day 88. Work the four tasks below alongside, one or two a day.

**An editorial states a lemma and you do not believe it.** Write it as "if P then Q" and hunt for a counterexample on small inputs: [[MTH-02.01]], [[CON-03.07]].

**You have a greedy idea and no proof.** Write the exchange argument in five sentences before you code: [[MTH-02.04]], [[MTH-02.08]].

**A problem says "print -1 if impossible".** Look for an invariant that the target state violates: [[MTH-02.07]].

**A simulation might not stop.** Name a whole-number measure that shrinks every round: [[MTH-02.06]].

**A recursive function returns a wrong value on small inputs.** Check the base cases against what the step reaches back to: [[MTH-02.05]].

**Not this article:**
- Sums, series and telescoping: [[MTH-03]].
- Writing full solutions for problems at the 2000 level: [[MTH-04]].
- Divisibility, gcd and primes as tools: [[MTH-01]].
- The solving routine and Pólya's questions: [[ADH-01]].

## When you're stuck on a problem like this

Walk down these eight checks in order. Stop at the first one that exposes the problem.

1. **What exactly is claimed?** Rewrite it as `Given:` and `Show:` with its range ([[MTH-02.01]]).
2. **Is it "for all" or "there is"?** A "for all" needs a proof or one counterexample. A "there is" needs one witness ([[MTH-02.01]]).
3. **Can you find a counterexample on a small input?** Try the edges first: zero, one, equal values, the maximum ([[CON-03.06]]).
4. **Is the conclusion a negation or an "or"?** Try the contrapositive ([[MTH-02.02]]).
5. **Does the claim split into a few shapes?** Try cases, and check that they cover everything ([[MTH-02.03]]).
6. **Is the claim "there is no…"?** Assume the opposite and look for a clash ([[MTH-02.04]]).
7. **Is it about every** `n`**, or about a loop that repeats?** Look for a base case and a step, or an invariant and a measure ([[MTH-02.05]], [[MTH-02.07]]).
8. **Does the proof paragraph use each of its four lines?** If a line is a feeling, turn it into an assert and test it ([[MTH-02.08]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| "P implies Q" in code | `!P \|\| Q`; it fails only when `P && !Q` |
| First element that breaks a rule | `if (cond(x) && !concl(x)) return i;` |
| "for all" / "there is" | `all_of(...)` / `any_of(...)` |
| Negate "for all P" | `any_of` with the negated test |
| Contrapositive of "A implies B" | "not B implies not A" |
| Check a claim on small `n` | a loop from 1 to a limit that prints the first failure |
| Cases by remainder | a table of `r = 0 .. m - 1` printed by a short program |
| Strong induction as code | a recursive function with the base cases, then a call on a smaller value |
| Invariant as a check | `assert(...)` at the top of the loop body |
| Termination as a check | `assert(measure < before);` after the update |
| Exhaustive check of a process | breadth-first search over states with a `set` of seen states |

**Proof skeletons.**

| Shape | Lines |
|---|---|
| Contrapositive | Assume not Q. ... Then not P. |
| Cases | Cases: A, B, C. They cover everything because ... In case A ... |
| Contradiction | Suppose the claim is false. ... This contradicts ... So the claim holds. |
| Induction | Base: P(first). Step: assume P(n); show P(n + 1). By induction, P(n) for all n. |
| Smallest counterexample | Let m be the smallest failure. Everything below m is fine. Then ... contradiction. |
| Invariant | True at the start. One move keeps it. The target violates it. |
| Loop proof | Claim. Invariant (start, round). Measure. Conclusion. |

**Numbers to remember.** Squares mod 4 are 0 or 1. Squares mod 8 are 0, 1 or 4. `n³ − n` is a multiple of 6. Among any `n + 1` whole numbers two share a remainder mod `n`. Euler's `n² + n + 41` is prime for `n = 0` to `39`.

**The three most common mistakes.** Proving the converse instead of the claim. A missing case in a split. An induction step that is false for the smallest `n`.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise reading a promise as an implication (01), a proof by cases turned into a search (02), the smallest counterexample (03) and an invariant that decides reachability (04). Plan about an hour and a half for all four.

**Run your code locally.** Open `learn/work/MTH-02/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · First broken promise

Read `k` and `n` (`1 ≤ k ≤ 10^9`, `1 ≤ n ≤ 2 · 10^5`), then `n` whole numbers between `-10^9` and `10^9`. A promise is made about the list: *if `a[i]` is a multiple of `k`, then `a[i+1]` is larger than `a[i]`*. It is checked for every `i` from 1 to `n - 1`. Print the first `i`, counting from 1, for which the promise is broken, or `0` if it is never broken. Zero and negative numbers can be multiples of `k`.

**Sample input**

```input
3 6
3 4 6 5 6 12
```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 01</summary>

A promise "if P then Q" is broken in exactly one case: P holds and Q does not. So for each `i` from 1 to `n - 1`, test whether `a[i]` is a multiple of `k` and, if so, whether `a[i+1] > a[i]`. Report the first `i` where the first is true and the second false. Positions where `a[i]` is not a multiple of `k` can never break the promise, whatever follows. Use `a[i] % k == 0`, which is also right for zero and for negative numbers in C++. The last element has no next element, so it is never checked.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — Zero is a multiple

```input
3 3
5 0 0
```

```output
2
```

**Test 2** — Equal neighbours break the promise

```input
4 3
4 4 8
```

```output
1
```

**Test 3** — The last element has no next

```input
5 3
4 9 10
```

```output
0
```

**Test 4** — Negative multiples

```input
4 3
-8 -9 5
```

```output
1
```

</details>

#### 02 · Club or strangers

Read `n` (`1 ≤ n ≤ 100`), then `n` lines of `n` characters, each `0` or `1`. Character `j` of line `i` is `1` if person `i` and person `j` have met. The table is symmetric and the diagonal is `0`. Look at all triples of people `i < j < k` in which the three pairs have either all met or all not met. Among those triples find the smallest one in dictionary order (compare `i` first, then `j`, then `k`). Print `i j k`, followed by `CLUB` if the three pairs have met, or `STRANGERS` if none of them has. If there is no such triple, print `NONE`.

**Sample input**

```input
5
01101
10100
11010
00101
10010
```

**Sample output**

```output
1 2 3 CLUB
```

<details class="spoiler">
<summary>Hint for 02</summary>

With `n ≤ 100` a triple loop over `i < j < k` is only about 160,000 steps. Go through the triples in dictionary order (`i` outermost, then `j`, then `k`) and stop at the first one whose three pairs are all `1` or all `0`. The first such triple is the answer, and the kind is the common value. Do not search for clubs first and strangers afterwards: that would not give the smallest triple overall. A theorem you will meet in [[MTH-02.03]] says that for six or more people some triple always exists, so `NONE` can only happen for five people or fewer.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — Five people in a ring

```input
5
01001
10100
01010
00101
10010
```

```output
NONE
```

**Test 2** — Four people in a line

```input
4
0100
1010
0101
0010
```

```output
NONE
```

**Test 3** — A star: the strangers come last

```input
4
0111
1000
1000
1000
```

```output
2 3 4 STRANGERS
```

**Test 4** — A club comes before the strangers

```input
6
011000
101000
110000
000000
000000
000000
```

```output
1 2 3 CLUB
```

</details>

#### 03 · First composite

Read `a`, `b`, `c` and `L` (`0 ≤ a ≤ 1000`, `0 ≤ b, c ≤ 10^9`, `0 ≤ L ≤ 2000`). Let `f(n) = a·n² + b·n + c`. Print the smallest `n` from `0` to `L` for which `f(n)` is **not** a prime number, or `-1` if `f(n)` is prime for every `n` in that range. The numbers `0` and `1` are not prime.

**Sample input**

```input
1 1 41 100
```

**Sample output**

```output
40
```

<details class="spoiler">
<summary>Hint for 03</summary>

Try `n = 0, 1, 2, …` in order and stop at the first value that is not prime: the first one found is the smallest, which is exactly the smallest-counterexample idea. Test a value `v` for primality by trial division up to `√v`: it is not prime when `v < 2` or when some `d` with `d·d ≤ v` divides it. Use `<=` in the condition `d·d ≤ v`, or the squares of primes will be wrongly accepted. The value can reach about `2 · 10^12`, so use `long long` for `f(n)` and for `d·d`. When the polynomial is a constant prime, the loop tries all `L + 1` values, about 2000 divisions of size `√c ≈ 3 · 10^4` each, which is fast.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A constant prime

```input
0 0 2 5
```

```output
-1
```

**Test 2** — One is not prime

```input
0 0 1 0
```

```output
0
```

**Test 3** — Composite exactly at the limit

```input
1 1 41 40
```

```output
40
```

**Test 4** — A value beyond 32 bits

```input
0 999999840 999999937 6
```

```output
3
```

</details>

#### 04 · Coins in pairs

Read `t` (`1 ≤ t`), then `t` strings made of the letters `H` (heads) and `T` (tails), one coin per letter. The total length of all strings is at most `2 · 10^5`. One move flips two **neighbouring** coins (positions `i` and `i + 1`). For each string print the least number of moves that turn every coin to heads, or `-1` if that is impossible.

**Sample input**

```input
3
HHTT
THT
HTH
```

**Sample output**

```output
1
2
-1
```

<details class="spoiler">
<summary>Hint for 04</summary>

A move changes the number of tails by `-2`, `0` or `+2`, so the parity of the number of tails never changes. That is the invariant: with an odd number of tails the answer is `-1`. With an even number the tails can be paired up. To fix a pair of tails at positions `p < q`, flip `(p, p+1)`, `(p+1, p+2)`, …, `(q-1, q)`, which takes `q - p` moves and leaves everything else as it was. Pair the tails in order of position, the first with the second, the third with the fourth, and so on, and add up the gaps. Pairing neighbours in the sorted list is cheapest, which you can confirm with a brute force over all states for strings of length up to 12, as in [[CON-03.07]]. Use `long long` for the total.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — Already all heads

```input
1
HHHH
```

```output
0
```

**Test 2** — An odd number of tails

```input
1
TTT
```

```output
-1
```

**Test 3** — Four tails that are not neighbours

```input
1
THTTHT
```

```output
4
```

**Test 4** — Single coins

```input
2
H
T
```

```output
0
-1
```

</details>

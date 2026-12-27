# Going further · Limits you can prove

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

The lessons say "the average settles down" and "becomes normal". This sheet makes such sentences exact. That is worth it, because one of the most common mistakes in finance is hidden here: to swap a limit and an average that may not be swapped.

### E06.02.b · What "gets close" means

A sequence x₁, x₂, … **converges** to x if you can win the following game every time. Somebody names a tolerance ε > 0, as small as they like. You name a position N. From N on, *every* member must lie within ε of x.

**Example.** x_n = (3n + 1)/n converges to 3. The distance is 1/n. Someone says ε = 0.01. You say N = 101, since 1/n < 0.01 for every n ≥ 101. For any ε, take N larger than 1/ε. That is a complete proof.

**Counterexample.** +1, −1, +1, −1 … does not converge. For ε = ½ no limit x can be closer than ½ to both +1 and −1.

The order matters: ε first, then N. "There is an N that works for all ε" would be a quite different sentence.

### E06.02.c · Events that can be decided

Random variables are functions on a set of outcomes. Which questions may we ask about them? Collect all events whose occurrence can be *decided* with some information. This collection is called a **σ-field** (say "sigma field"). It must satisfy three rules:

1. The certain event belongs to it.
2. If A can be decided, so can "not A".
3. If A₁, A₂, … can be decided, so can "at least one of them", even for infinitely many.

**Example.** Two days, each up or down. The outcomes are UU, UD, DU, DD. After day 1 you can decide four events: nothing, {UU, UD}, {DU, DD}, everything. "Both days up" is not among them. After day 2 there are 16.

A variable is **measurable** with respect to this information if its value can be read off from it. The price after day 1 is measurable after day 1, the final price is not. So *look-ahead* has an exact meaning: a signal that is not measurable with respect to the information of its day.

### E06.02.d · Almost surely and in probability

For random variables there are several kinds of "gets close":

- **Almost surely:** for (practically) every single path, the sequence of numbers converges.
- **In probability:** at each late time, the chance of being far away is small.
- **In mean:** the average distance E|X_n − X| goes to 0.

The second does not imply the first. Here is the classic **typewriter**. Draw one number U in [0, 1]. The first window is the entire interval. Then a window of width ½ moves across: first the left half, then the right. Then one of width ¼ in four steps, then ⅛, and so on. X_n = 1 if U lies in the n-th window, otherwise 0.

The chance P(X_n = 1) is the width, and it goes to 0. So X_n → 0 *in probability*. But every window size passes over U once:

```output
U = 0.3 is hit at n = [1, 2, 5, 10, 20, 41, 83, 166, 332, 665]
```

For U = 0.3 the 1 comes back again and again, for ever. *No* path settles down.

In a risk report: "the chance of a breach *on day n* goes to zero" is a statement in probability. "From some day on there will never again be a breach" is almost surely. The first is compatible with infinitely many breaches.

### E06.03.b · When may the limit pass through the average?

Suppose X_n → X almost surely. Does E[X_n] → E[X] follow? **No.** Draw U once, and let X_n = n if U < 1/n, otherwise 0.

- For every U > 0 the sequence is 0 as soon as n > 1/U. So X_n → **0**.
- But E[X_n] = n × 1/n = **1**, for every n.

![Three rectangles of equal area: the larger n, the narrower and higher.](figures/spikes.svg)

The average of 1 does not disappear, it moves into a rarer and rarer, larger and larger value.

**You know this as a betting system.** Double the stake until the first win. After n rounds:

```output
n =  3: win 1 with chance 0.8750000, lose 7 otherwise, mean 0.0
n = 10: win 1 with chance 0.9990234, lose 1,023 otherwise, mean 0.0
n = 20: win 1 with chance 0.9999990, lose 1,048,575 otherwise, mean 0.0
```

"In the end I always win 1" is right, almost surely. The mean is 0 at *every* time. The missing 1 lies in the loss of a million with a chance of one in a million. Whoever sells far out-of-the-money options without a limit reports this same smooth path (E06.04).

### The theorem that allows it

**Dominated convergence.** If X_n → X almost surely, and there is *one* variable G with |X_n| ≤ G for all n and E[G] < ∞, then E[X_n] → E[X].

<details class="proof">
<summary>Proof, in two steps</summary>

**Step 1: bounded.** First let |X_n| ≤ M and |X| ≤ M with a fixed number M. Choose ε > 0. Split according to whether X_n is closer to X than ε:

|E[X_n] − E[X]| ≤ E|X_n − X| ≤ ε + 2M × P(|X_n − X| > ε).

Almost sure convergence implies convergence in probability, so the last chance goes to 0. What remains is at most ε, and ε was arbitrary.

**Step 2: only dominated.** Cut everything off at height M. The part of G above M has the average E[G · 1(G > M)]. Since E[G] is finite, this goes to 0 as M grows. Outside the event G > M all variables are bounded by M, so step 1 applies there. Inside it, |X_n − X| ≤ 2G. Together:

|E[X_n] − E[X]| ≤ (something that goes to 0 for fixed M) + 2E[G · 1(G > M)].

First choose M so large that the second part is below ε, then n so large that the first is. ∎

Where was the condition used? *Once*, at "E[G] is finite". In our example the smallest possible G is the largest value of the whole sequence, about 1/U. Its average is infinite.

</details>

### A near miss

Change one thing: Y_n = n if U < 1/n². Now the smallest dominating variable is about 1/√U, and its average is finite. The theorem applies, and E[Y_n] = 1/n does go to 0:

```output
    n   P(X_n>0)   E[X_n]             P(Y_n>0)   E[Y_n]
    1     1.0000    1.000             1.000000   1.0000
   10     0.1000    1.000             0.010035   0.1003
  100     0.0100    1.004             0.000105   0.0105
 1000     0.0010    0.991             0.000001   0.0010

largest value of the whole sequence for each U, average over the first m numbers
m =     1,000: sup X     5.85   sup Y  1.54
m =    10,000: sup X    10.34   sup Y  1.63
m =   100,000: sup X    27.92   sup Y  1.66
m = 1,000,000: sup X    13.71   sup Y  1.64
```

Look at the lower table. The average of sup Y settles at 1.64 (exactly: 1 + ¼ + 1/9 + … = π²/6). The average of sup X jumps about and does not settle: a simulation cannot calculate an infinite mean, and it does not warn you either.

> [!watch] Where this bites in practice
> "The price of the option is the average payoff, so let the number of steps go to infinity" swaps a limit and an average. For a put (bounded payoff) that is harmless. For a payoff that grows without a limit, you need a dominating variable, or the result can be wrong although every single path converges.

### Exercises

**1.** Prove that x_n = 5 + 2/√n converges to 5. Give N for ε = 0.01.

<details class="answer">
<summary>Solution</summary>

The distance is 2/√n. It is below ε as soon as √n > 2/ε, so n > 4/ε². For ε = 0.01: n > **40,000**. For every ε, any N above 4/ε² will do, which is the proof.

</details>

**2.** Three days, each up or down. How many events can be decided after day 1, after day 2, after day 3?

<details class="answer">
<summary>Solution</summary>

After day k there are 2^k groups of outcomes that cannot be told apart, and an event is any selection of groups: 2^(2^k). So **4, 16, 256**.

</details>

**3.** Let Z_n = √n if U < 1/n, otherwise 0. Limit, average and dominating variable?

<details class="answer">
<summary>Solution</summary>

Z_n → 0 almost surely. E[Z_n] = √n/n = 1/√n → 0, so the averages do converge here. The largest value of the sequence is about 1/√U with the finite mean 2, so dominated convergence **applies**.

</details>

**4.** For X_n = n if U < 1/n, E[X_n] = 1 for all n, although the limit is 0. Fatou's lemma says: for X_n ≥ 0, E[lim X_n] ≤ lim E[X_n]. Check it, and say in words what it promises.

<details class="answer">
<summary>Solution</summary>

0 ≤ 1 ✓. Average can *get lost* in the limit, but none can appear from nothing, as long as the variables are not negative. For losses without a limit (doubling the stake: X_n = −(2^n − 1) with a small chance) that protection is missing: there the limit is +1, the averages 0.

</details>

**5.** A strategy's paper reports: "for each scenario the hedging error goes to zero as we trade more often, so the average error is zero as well." What do you ask?

<details class="answer">
<summary>Solution</summary>

Is there **one** variable with a finite mean that bounds the error for *all* trading frequencies? If the error can become huge in rare scenarios (jumps, a gap at expiry), the average of the errors need not go to zero.

</details>

### The whole program

Run it with `python learn/quant/topics/E06/lab/further.py` from the project folder. Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""Convergence with one random number U for the whole sequence."""
import numpy as np

rng = np.random.default_rng(1)
u = rng.random(1_000_000)
print("X_n = n if U < 1/n, else 0          Y_n = n if U < 1/n^2, else 0")
print("    n   P(X_n>0)   E[X_n]             P(Y_n>0)   E[Y_n]")
for n in (1, 10, 100, 1000):
    x, y = n * (u < 1 / n), n * (u < 1 / n**2)
    print(f"{n:5}   {np.mean(x > 0):8.4f}   {x.mean():6.3f}            {np.mean(y > 0):9.6f}   {y.mean():6.4f}")

print("\nlargest value of the whole sequence for each U, average over the first m numbers")
for m in (10**3, 10**4, 10**5, 10**6):
    print(f"m = {m:>9,}: sup X {np.floor(1 / u[:m]).mean():8.2f}   sup Y {np.ceil(1 / np.sqrt(u[:m]) - 1).mean():5.2f}")

print("\ndoubling the stake until the first win, at most n rounds")
for n in (3, 10, 20):
    print(f"n = {n:2}: win 1 with chance {1 - 2.0**-n:.7f}, lose {2**n - 1:,} otherwise, mean {(1 - 2.0**-n) - 2.0**-n * (2**n - 1):.1f}")

print("\ntypewriter: blocks of length 1/2, 1/4, 1/8 ... walk across [0, 1]")
hits = [k for k in range(1, 1024) if (k - 2 ** (k.bit_length() - 1)) / 2 ** (k.bit_length() - 1) <= 0.3 < (k - 2 ** (k.bit_length() - 1) + 1) / 2 ** (k.bit_length() - 1)]
print("U = 0.3 is hit at n =", hits)
```

</details>

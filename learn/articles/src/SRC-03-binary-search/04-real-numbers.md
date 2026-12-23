---
id: SRC-03.04
title: Binary search on real numbers
level: L3
hard: false
prereqs: [SRC-03.03]
cues: ["answer with absolute or relative error 1e-6", "print the answer with 6 decimals", "find x such that f(x) = target", "root of a function", "binary search on doubles", "my double binary search never ends", "how many iterations of binary search", "bisection method", "monthly payment or interest rate"]
---
> [!story] No square-root key
> Your calculator has lost its square-root key, and you need √2 to six decimal places. One honest method: try 1.000000, 1.000001, 1.000002 and so on, squaring each, until the square passes 2. That works, but it takes 414,214 tries.
>
> Now make it worse. A problem asks for a number somewhere between 0 and 10^9, accurate to 10^-7. Stepping by 10^-7 would take 10^16 tries. At 10^8 tries a second, that is about three years.
>
> Binary search should help: "is x too big?" flips once, from no to yes, as x grows. But the template from [[SRC-03.03]] stops when the two markers are **neighbours**, and on the number line there are no neighbours. Between any two numbers there is always another one, halfway between. So when do you stop? This section answers that question, and it shows a trap that has caught many contestants: a loop that looks finished on paper and never ends on a computer.

### The picture: a shower dial

> [!picture] Finding the right temperature on a shower dial
> You step into a strange shower with a smooth dial. Turned fully left it runs ice cold, and fully right it runs scalding hot. Somewhere in between is the setting you want: the hottest water that is still not too hot.
>
> You remember two facts: one position that is certainly too cold, and one that is certainly too hot. You turn the dial halfway between them and feel the water. Too hot? That position is your new "too hot" mark. Not too hot? It becomes your new "fine" mark. Each try halves the stretch of dial you are unsure about.
>
> The dial has no clicks, so there is no "next position" to stop at. You stop when the stretch between your two marks is smaller than you care about. In practice you decide in advance: "I will adjust ten times, and then that's my temperature."
>
> | At the shower | In the search |
> |---|---|
> | The dial position | The real number x |
> | "Is the water too hot?" | The question f(x) > L, where f grows with x |
> | A position known to be fine | lo, with f(lo) ≤ L |
> | A position known to be too hot | hi, with f(hi) > L |
> | Turning halfway between the two marks | mid = lo + (hi − lo) / 2 |
> | Too hot: that is the new "too hot" mark | hi = mid |
> | Fine: that is the new "fine" mark | lo = mid |
> | No clicks on the dial | No "next number" on the real line |
> | "I will adjust ten times" | A fixed number of rounds |
> | Your hand cannot feel a tiny turn | A `double` cannot hold numbers closer together than its spacing |
>
> The picture has limits. They are listed under "Where the picture breaks".

### The idea in plain words

Keep two numbers, lo and hi, with the answer always between them. Try the middle, ask your yes-or-no question, and move lo or hi there. Each round halves the gap between them. On real numbers the gap never reaches zero, so instead of waiting for neighbours, you run a fixed number of rounds that is surely enough, usually 100, and then take lo or hi as the answer.

### A tiny example by hand

Find √2: the largest x with x · x ≤ 2. Start with lo = 1, because 1 · 1 = 1 is not too big, and hi = 2, because 2 · 2 = 4 is too big. A program that runs the search and logs the first eight rounds printed:

{{trace: SRC-03/sqrt2.trace.md}}

Follow the first rounds. The middle of 1 and 2 is 1.5, and 1.5² = 2.25 is too big, so hi = 1.5. The middle of 1 and 1.5 is 1.25, and 1.25² = 1.5625 is fine, so lo = 1.25. Every round, the last column halves exactly: 0.5, 0.25, 0.125, and so on.

After 20 rounds the gap is below one millionth, and both markers agree with √2 = 1.414213… to six decimal places. After 100 rounds, lo and hi are two **neighbouring doubles**: no `double` lies between them. And hi is exactly the value the library's `sqrt(2)` returns.

> [!pause] Quick check
> After 8 rounds the gap is 0.003906. Without running anything, how big is the gap after 18 rounds?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Ten more halvings divide it by 2¹⁰ = 1024. 0.003906 / 1024 is about 0.0000038, a little under 4 millionths. The program's value after 20 rounds, 9.537e-07, is four times smaller again, as two more halvings should make it.
>
> </details>

![Four bars, each half as long as the one before, around the square root of two](img/interval.svg)

### The precise version

**The setting.** Sannemo states the task this way [[book:PAPS:191|(p. 179 printed)]]: you have a function f that never decreases as x grows, and a limit L. You want the greatest x with f(x) ≤ L. In the √2 example, f(x) = x² and L = 2.

**The bracket.** You need two starting numbers with

$$f(lo) \le L < f(hi)$$

In words: at lo the answer to "too big?" is no, and at hi it is yes. These two numbers play the part of the walls in [[SRC-03.03]], with one difference: here they are real values that you **can** check, and you should. A check with `assert` costs two calls of f and catches a wrong wall at once.

**The method.**
1. Choose lo and hi with f(lo) ≤ L < f(hi), and check both.
2. Repeat a fixed number of times, usually 100:
   - mid = lo + (hi − lo) / 2;
   - if f(mid) > L, set hi = mid, otherwise set lo = mid.
3. The answer lies between lo and hi, which are now as close as `double` numbers can be. Return lo, the "fine" side, or hi when the question asks for the first "yes".

```pseudo
assert f(lo) ≤ L and L < f(hi)
repeat 100 times
    mid ← lo + (hi − lo) / 2
    if f(mid) > L
        hi ← mid
    else
        lo ← mid
return lo
```

**Bisection for roots.** The same loop finds where a function crosses zero. Skiena describes it for a continuous function f with f(l) > 0 and f(r) < 0: there must be a root between l and r, and testing the sign of f at the middle halves the window each time [[book:ADM:166|(p. 150 printed)]]. Halim's book adds the condition that matters for contest use: the two ends must give opposite signs, and f must be monotone between them [[book:CP4-1:180|(p. 150 printed)]]. Both are the bracket rule f(lo) ≤ L < f(hi) in another form.

> [!booknote] Three names for one idea
> Halim's book points out that three names are used for the same principle of halving the range of possible answers [[book:CP4-1:179|(p. 149 printed)]]. The **binary search algorithm** finds an item in a sorted array. The **bisection method** finds a root of a function, the name used in numerical analysis. **Binary search the answer** turns an optimisation problem into a yes-or-no question (SRC-05). This section uses all three words, and they mean the same loop.

### Why it works

**The reason in one breath:** the bracket f(lo) ≤ L < f(hi) stays true in every round, so the answer never leaves [lo, hi], and the width of [lo, hi] halves each round.

**Here is why, step by step.** Let x* be the boundary: the point where f passes L.
1. **At the start the answer is inside.** f(lo) ≤ L means lo is at or below x*. L < f(hi) means hi is above x*.
2. **Each round keeps it inside.** If f(mid) > L, mid is above x*, and hi = mid keeps x* below hi. Otherwise mid is at or below x*, and lo = mid keeps x* at or above lo. This is the promise of [[SRC-03.03]], with real numbers in place of indices.
3. **Each round halves the gap.** With exact arithmetic, the new gap is exactly half the old one, whichever side moves. After k rounds the gap is

$$\frac{hi - lo}{2^k}$$

   In words: the starting gap divided by 2, k times over.
4. **So both markers are close to the answer.** x* lies between lo and hi, so each of them is within one gap of x*.

**A check on the tiny example.** The starting gap is 1, so after 20 rounds the gap should be 1 / 2²⁰ = 9.537·10^-7. The program printed exactly that, and √2 = 1.41421356… lies between the printed lo = 1.4142131805 and hi = 1.4142141342.

**Does f need to be smooth?** For "the greatest x with f(x) ≤ L", no. The proof only used that f never decreases. f may jump, and the search still closes in on the point of the jump. For "find x with f(x) = 0" you need more: if f jumps from negative to positive without passing 0, the search finds the jump, but there is no x where f(x) = 0. Skiena asks for a continuous f for that reason.

### What a double can and cannot do

Step 3 said "with exact arithmetic". A computer does not have exact arithmetic. A `double` stores about 15 to 16 significant digits, so the numbers it can hold have gaps between them. Near 1 the gap is tiny, about 2·10^-16. Near 10^12 it is about 10^-4. When lo and hi become two neighbouring doubles, the computed middle equals lo or hi, and from then on nothing changes.

This is harmless in a loop with a fixed number of rounds: the extra rounds do nothing. It is a disaster in a loop that waits for the gap to become small. This loop, from a real run, searches near 10^12 and waits for a gap below 10^-7. It was stopped by force after 200 rounds:

{{trace: SRC-03/epsloop.trace.md}}

From round 13 on, the gap is stuck at 1.221·10^-4. No two doubles near 10^12 are closer than that, so the condition "gap > 10^-7" can never become false. Without the cap, the program would run until the judge kills it, and the verdict would be "Time limit exceeded" on a problem you had solved.

Sannemo gives the rule of thumb [[book:PAPS:193|(p. 181 printed)]]: if your numbers are around 10^x, a precision below 10^(x−15) may never be reached. At 10^12 that means anything below 10^-3 is dangerous. The trap depends on **where** the answer is, which makes it nasty. In a test run on [0, 10^9] with a precision of 10^-9, an answer near 3.3 finished in 60 rounds, but an answer near 5·10^8 was still running after 1,000 rounds. Near 5·10^8 the doubles are 5.96·10^-8 apart, more than the 10^-9 asked for.

**The fix is a fixed number of rounds.** Sannemo's version runs 60 rounds. Learn uses 100, which is enough for any range of doubles and costs only 40 more calls of f.

### How many rounds are enough

To shrink a gap G below a precision p, you need k halvings with G / 2^k ≤ p, which means 2^k ≥ G / p, so

$$k = \left\lceil \log_2 \frac{G}{p} \right\rceil$$

In words: count how many times you must double the precision to reach the starting gap. This program counted halvings directly and compared the count with the formula:

{{trace: SRC-03/rounds.trace.md}}

The row 10^9 down to 10^-7 is Sannemo's example: 54 rounds [[book:PAPS:194|(p. 182 printed)]]. The row 1,100 down to 10^-9 matches the size of Halim's loan example, where he says about 40 rounds are enough [[book:CP4-1:180|(p. 150 printed)]]. Even a gap of 10^18 needs only 60 rounds to reach 1. In exact arithmetic, 100 rounds divide the initial gap by `2^100 ≈ 1.27 · 10^30`. Floating-point rounding can stop the interval shrinking earlier.

**What it costs.** k rounds call f k times. With 100 rounds and an f that takes O(m) time, the search takes 100 · m steps. In the example below, m is at most 360 months, so one search is about 36,000 steps.

### Printing the answer

A search to 15 digits is wasted if you print 6. By default, `cout` prints 6 **significant** digits, and it switches to scientific notation for big numbers. This table was printed by a program that sends the same values to `cout` in three ways:

{{trace: SRC-03/precision.trace.md}}

- Plain `cout` printed 1050000 as `1.05e+06` and √2 as `1.41421`. The first is the right value in scientific notation, which is rarely what a statement asks for. The second is off by about 3.6·10^-6, too far for a 10^-6 check.
- `fixed << setprecision(2)` gives 2 digits after the point. That is right for money, but it shows 0.0028284 as `0.00`.
- `fixed << setprecision(6)` gives 6 digits after the point.

When a statement says "absolute or relative error at most 10^-6", print with `fixed` and at least 7 to 9 digits after the point. Set it once, at the start of `main`, as the code below does.

### The code

**Teaching version.** The example problem below needs this function: the debt left after paying a fixed amount every month.

{{code: SRC-03/loan.teach.cpp region=debt}}

And the search for the payment:

{{code: SRC-03/loan.teach.cpp region=payment}}

- `lo = 0` is a sure "not enough": paying nothing leaves debt, as long as the loan is positive.
- `hi = loan * (1 + rate)` is a sure "enough": paying that much in the first month clears everything, and later payments only push the debt below zero.
- The two `assert` lines check the bracket before trusting it.
- `for (int round = 0; round < 100; round++)` is the fixed number of rounds. It ends after exactly 100 rounds, whatever the doubles do.
- The question is "is this payment enough?", which goes no … no yes … yes as the payment grows, and the code returns hi, the "enough" side.

**Contest version.** The loop, as a reusable function:

{{code: SRC-03/loan.contest.cpp region=snippet}}

Both versions were checked on 1,000 random loans and 5 hand-made ones against a different method: the closed formula for equal payments, worked out in `long double`. The answers had to agree to within 10^-6, relative to their size.

### Example problem E1: Equal monthly payments

**The statement.** You borrow v money at a monthly interest rate of p percent and repay it in m equal payments, one at the end of each month. Each month, the bank first adds p percent interest to what you owe, and then takes off your payment. After the m-th payment you must owe exactly nothing. Find the payment, with an error of at most 10^-6. Limits: v up to 10^6, p from 0 to 5, m from 1 to 360.

Take v = 12,000, p = 1 and m = 12 as the running example.

**First thought: divide.** 12,000 / 12 = 1,000 a month would clear the loan with no interest. With interest you must pay more than 1,000, but how much more is not clear, because each month's interest depends on what is still owed.

**Second thought: a formula.** There is a closed formula for this exact setting, and the stress test uses it as the reference. But contest statements rarely stay this clean. A different first payment, a fee every third month, or a rate that changes halfway, and the formula is gone. The search below survives every such change, because it only needs a way to simulate the months.

**The key observation.** Simulating is easy: given a payment d, run the m months and see what is left. And paying more never leaves you owing more. So "is d enough?" goes no … no yes … yes as d grows. The answer is the boundary, which is a binary search on real numbers.

**Choosing the bracket.** lo = 0 is not enough, since nothing is ever paid. hi = v · (1 + p/100) is enough, since it clears the whole loan in the first month. For the running example, that is 0 and 12,120.

**The search.** This trace was printed by a program running the search on the example:

{{trace: SRC-03/loan.trace.md}}

Round 1 tries 6,060 a month, far too much: the bank would owe you 63,334.07 at the end. Round 4 tries 757.50, which leaves 3,914.90 unpaid. By round 8 the payment is between 1,041.56 and 1,088.91. After 100 rounds the program settled on 1066.185464, which leaves a debt of about −2.5·10^-12: zero, up to the rounding of doubles.

**Cost.** 100 rounds, each simulating at most 360 months: 36,000 steps per question.

**Whole cents.** If the statement asks for the payment in whole cents, rounded up, do not search reals and then round. Search whole numbers of cents with the template of [[SRC-03.03]], asking "does paying c cents a month clear the loan?". The stopping rule is then exact, and nothing needs decimals. Whenever the answer is a whole number of something, prefer the integer template.

### Where the picture breaks

- **A real shower has a delay.** The water takes seconds to change temperature. f(mid) answers at once.
- **Your hand is a fuzzy judge.** Near the right temperature you cannot tell "fine" from "a bit too hot". The code's question is exact for every value it computes. The fuzziness comes only from the spacing of doubles, and that is where the picture fits surprisingly well.
- **A shower mixer may not be monotone.** Old plumbing can turn cold again past a point. The search needs a question that flips exactly once, and on a non-monotone f it quietly returns some crossing point, not necessarily the one you want.
- **People do not turn exactly halfway.** Like the dictionary reader in [[SRC-03.01]], you would guess from how hot the water feels. Methods that guess from the value of f do exist and can be much faster. Skiena notes that root-finding methods based on interpolation converge faster than bisection. Bisection, though, is simple, robust, and as good as possible when you know nothing else about f [[book:ADM:166|(p. 150 printed)]].

### Mistakes and misconceptions

> [!watch] Looping until the gap is tiny
> `while (hi - lo > 1e-9)` can run forever when the numbers are large. Smallest breaking case: lo = 0, hi = 10^9 with the answer near 5·10^8. Doubles there are 5.96·10^-8 apart, and the loop was still running after 1,000 rounds. Run a fixed number of rounds instead.

> [!watch] A bracket that does not bracket
> If the true answer is outside [lo, hi], the search does not complain: it slides to the nearest end and returns it. Smallest breaking case: √2 searched on [1, 1.4]. Every middle is "fine", lo creeps up to 1.4, and 1.4 is returned. Check f(lo) ≤ L < f(hi) with `assert` before the loop.

> [!watch] Too few rounds
> From a starting width of `10^9`, 30 halvings leave about `0.93`. For a target width of `10^-6`, the exact-arithmetic bound is `⌈log₂(10^9 / 10^-6)⌉ = 50` rounds. Check that the type can resolve that width near the answer.

> [!watch] Printing with the default precision
> Plain `cout << x` shows 6 significant digits. Smallest breaking case: 1050000.0 printed as `1.05e+06`, and √2 printed as `1.41421`, which fails a 10^-6 check. Write `cout << fixed << setprecision(9);` once at the start.

> [!watch] Integer division inside f
> Reading the rate as an `int` and writing `percent / 100` gives 0 for every rate below 100 percent. Smallest breaking case: the example loan with p = 1. The rate became 0, and the search returned 1000.00 instead of 1066.19. Read real values into `double`, or write `percent / 100.0`.

> [!watch] Using float instead of double
> A `float` keeps only about 7 significant digits. Smallest breaking case: the √2 search in `float` stopped with lo = 1.414213538 and hi = 1.414213657, a gap of about 1.2·10^-7 that no further round could shrink. Use `double`, and `long double` when you need a little more.

> [!watch] Searching reals when the answer is whole
> If the answer is a number of cents, seconds or items, a real search adds rounding problems for nothing. Smallest breaking case: 1,000 repaid over 3 months at 0 percent, in whole cents. The real search printed 333.333333, which rounds to 333.33, but three payments of 333.33 leave 0.01 unpaid. The right answer is 333.34. Search integers with the template from [[SRC-03.03]].

### Check yourself

**1. Predict the output.**
Run the square-root search for √3 on [1, 2] with the question "mid · mid > 3?". Give the first three middles and the moves.

<details class="answer">
<summary>Answer</summary>

1.5: 2.25 is not too big, so lo = 1.5. Then 1.75: 3.0625 is too big, so hi = 1.75. Then 1.625: 2.640625 is not too big, so lo = 1.625. √3 = 1.732… is between 1.625 and 1.75, as promised.

</details>

**2. Compute by hand.**
How many rounds shrink a gap of 100 to at most 10^-6?

<details class="answer">
<summary>Answer</summary>

100 / 10^-6 = 10^8, and log₂ 10^8 ≈ 26.6, so 27 rounds. A program that halved 100 until it reached 10^-6 also counted 27.

</details>

**3. True or false, with a reason.**
After 100 rounds of bisection on [0, 1], the answer is accurate to 100 binary digits.

<details class="answer">
<summary>Answer</summary>

False. A `double` holds 53 binary digits. Once lo and hi are neighbouring doubles, the middle equals one of them and further rounds change nothing. The extra rounds are harmless, but they cannot add accuracy that the type does not have.

</details>

**4. Find the bug.**
`double lo = 0, hi = 1e9; while (hi - lo > 1e-9) { … }` passes every sample, then gets "Time limit exceeded" on one hidden test. Why only one?

<details class="answer">
<summary>Answer</summary>

Whether the loop ends depends on where the answer is. Near 0, doubles are very close together, and the gap can reach 10^-9. Near 5·10^8, neighbouring doubles are 5.96·10^-8 apart, so the gap can never get below 10^-9. Only the tests with a large answer loop forever. Replace the condition with 100 fixed rounds.

</details>

**5. What changes if …**
f **decreases** as x grows, like the debt left in the loan problem?

<details class="answer">
<summary>Answer</summary>

Only the question. Ask the question whose answer goes no … no yes … yes as x grows. For the loan, "is the debt left ≤ 0?" is no for small payments and yes for big ones. The loop is unchanged.

</details>

**6. Explain it back.**
In three sentences, explain why a fixed number of rounds is safer than a precision test on real numbers.

<details class="answer">
<summary>Answer</summary>

Adjacent floating-point values can be farther apart than the requested tolerance. Then the midpoint rounds to an endpoint, so the interval can stop shrinking while the width test still asks for another round. A fixed count guarantees termination, but accuracy still depends on the initial width, the count and the precision of the type.

</details>

### Variants and next steps

- **Relative precision.** Instead of a fixed number of rounds, some people stop when hi − lo ≤ 10^-9 · max(1, |lo|). That adapts to the size of the numbers. It works, but a fixed count is simpler and cannot go wrong.
- **The answer as a time, a length or a speed.** Many problems ask for the smallest time, the longest length or the fastest speed that satisfies some condition. That is binary search on the answer with real numbers, in SRC-05.
- **Functions that rise and then fall.** For the highest point of a hill-shaped function, bisection on "is the function still rising here?" works. It needs care when the function is flat in places. [[SRC-03.05]] shows the integer version, and ternary search (SRC-08) handles the real one.
- **Faster root finding.** Newton's method and the secant method use the value of f, not only its sign, to guess where the crossing is. They usually converge much faster, but they need more from f, and they can fail where bisection cannot.

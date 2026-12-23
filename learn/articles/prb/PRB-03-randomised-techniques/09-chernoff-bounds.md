---
id: PRB-03.09
title: "Chernoff bounds"
level: L6
hard: true
prereqs: [PRB-03.08]
cues: ["Chernoff bound", "sum of independent indicators is concentrated", "majority vote amplification", "balls into bins maximum load", "how many samples", "exponentially small failure"]
---

> [!story] A thousand coins
> You toss a fair coin 1,000 times. What is the chance of 600 or more heads? Markov's inequality says at most 0.83. Chebyshev says at most 0.025. The truth is about $1.4 \cdot 10^{-10}$.
>
> The first two bounds were not wrong. They were far too modest. They knew only the mean, or the mean and the spread.

A sum of many independent small things has a much thinner tail than that. **Chernoff bounds** capture it, and they are why repeating a randomised method works so well.

### The picture: a crowd of independent voters

> [!picture] One loud voice cannot move a crowd
> Each of a thousand people flips their own coin and votes heads or tails. For heads to reach 600, a hundred extra people must all lean the same way by chance. Each extra one is another coincidence, and coincidences multiply.
>
> | In the crowd | In the mathematics |
> |---|---|
> | one voter | one independent 0/1 variable |
> | the tally | their sum $T$ |
> | the usual tally | the mean $E[T]$ |
> | a landslide by chance | $T$ far above the mean |
> | every extra voter leaning | a product of small chances |

**Where the picture breaks.** Real voters talk to each other. Chernoff needs **mutual independence**: one person's flip must not sway another's.

> [!picture] A rubber band
> A second picture: a rubber band. The further you pull the tally from its mean, the harder it snaps back, and the pull grows with the size of the crowd.
>
> | With the band | With the bound |
> |---|---|
> | stretch distance | how far above the mean, $c$ |
> | stiffness | the mean itself |
> | force | the exponent |

**Where this picture breaks.** A rubber band pulls equally both ways. The upper and lower bounds have different formulas.

### The idea in plain words

Markov's bound on a number $T$ is weak. But apply it to $c^T$ instead. A big $T$ makes $c^T$ enormous, and the average of $c^T$ is a product of one factor for each independent voter. So the bound decays exponentially.

### A tiny example by hand

The table compares all three bounds with the exact chance of at least 60 % heads.

{{trace: PRB-03/09.trace.md}}

> [!pause] Predict
> At 20 tosses, which bound is useless?
>
> <details class="answer">
> <summary>Chebyshev is above 1 and Chernoff is near 1</summary>
>
> Chebyshev gives 1.25, which says nothing, and Chernoff gives 0.83. Small crowds are not concentrated.
>
> </details>

At 1,000 tosses Markov has not moved, Chebyshev has fallen to 0.025, and Chernoff to about $8 \cdot 10^{-5}$. The exact chance is far smaller still. A bound is a ceiling, not an estimate.

![Heads in 100 tosses: a narrow hill with a thin tail above 60.](img/09.svg)

### The precise version

Let $T = T_1 + \cdots + T_n$ with the $T_i$ mutually independent, each in $[0, 1]$, and $\mu = E[T]$. Then for every $c \ge 1$,

$$P(T \ge c\mu) \le e^{-(c \ln c - c + 1)\mu}.$$

In words: the chance of reaching $c$ times the mean falls exponentially in the mean. The exponent is 0 at $c = 1$ and grows as $c$ grows.

For the other side, with $0 < \delta < 1$,

$$P(T \le (1 - \delta)\mu) \le e^{-\mu\delta^2/2}.$$

KT writes the upper bound with $c = 1 + \delta$ as $\big(e^\delta / (1+\delta)^{1+\delta}\big)^\mu$, which is the same thing. The statements are in [[book:KT:784|KT §13.9 (p. 758)]] and [[book:MCS:942|MCS §20.5 (p. 934)]].

{{code: PRB-03/chernoff.hpp region=tail}}

The function `binomial_tail` computes the exact chance with a one-dimensional DP, so you can always compare a bound with the truth for small sizes.

### Why it works

> [!why] Exponentiate, then use Markov
> The trick is to change the variable so that large values are exaggerated, then spend independence to split the average into a product.

**Step 1.** For $c > 1$, the event $T \ge c\mu$ is the same as $c^T \ge c^{c\mu}$, because $c^x$ grows. So by Markov,

$$P(T \ge c\mu) \le \frac{E[c^T]}{c^{c\mu}}.$$

**Step 2.** Independence gives $E[c^T] = E[c^{T_1}] \cdots E[c^{T_n}]$. This step fails without it.

**Step 3.** For $v$ in $[0,1]$, $c^v \le 1 + (c-1)v$, because the curve $c^v$ lies below the straight line joining its ends. Take expectations: $E[c^{T_i}] \le 1 + (c-1)E[T_i] \le e^{(c-1)E[T_i]}$, using $1 + z \le e^z$.

**Step 4.** Multiply: $E[c^T] \le e^{(c-1)\mu}$. Divide by $c^{c\mu} = e^{c \ln c\,\mu}$. The result is the stated bound.

The lower side uses the same steps with $c < 1$. For the form $e^{-\mu\delta^2/2}$, a calculus inequality tidies the exponent; see the book for that line.

**Check on the coins.** For $n = 1000$, $\mu = 500$, $c = 1.2$: the exponent is $(1.2 \ln 1.2 - 0.2) \cdot 500 \approx 9.39$, so the bound is $e^{-9.39} \approx 8.3 \cdot 10^{-5}$. That matches the table.

### What it costs

The bound is a single formula, so it costs nothing to evaluate. The exact DP costs $O(n^2)$.

> [!pause] Recap
> Three bounds, three amounts of knowledge. Markov needs the mean, Chebyshev the variance, Chernoff independence. Which one still holds for pairwise independent variables?
>
> <details class="answer">
> <summary>Markov and Chebyshev</summary>
>
> Chernoff needs mutual independence, to split the product in step 2.
>
> </details>

### Example problem E1: a vote of repeated runs

> A method returns yes or no and is wrong with probability 0.4 each time, independently. You want the majority of many runs to be wrong at most once in a billion.

**Idea.** Run it $k$ times and take the majority. The majority is wrong only if more than half of the runs are wrong. The expected number of wrong runs is $0.4k$, and "half" is $0.5k$, a factor $c = 1.25$ above the mean.

**Bound.** The exponent is $(1.25 \ln 1.25 - 0.25) \cdot 0.4k \approx 0.0116 k$. Setting $e^{-0.0116 k} \le 10^{-9}$ gives $k \approx 1{,}790$.

**Exact.** The program finds the smallest odd $k$ directly.

{{code: PRB-03/chernoff.hpp region=majority}}

The second table of the trace gives 881 runs for error 0.4 and target $10^{-9}$, about half of what the bound asks. With error 0.25 only 125 are needed. The closer the single error is to one half, the more runs you need, roughly in proportion to $1/(0.5 - \varepsilon)^2$. This is the trick of [[book:SHP:320|SHP §9.7 (p. 302)]].

### Example problem E2: the fullest server

> You give $n$ jobs to $n$ servers, each at random. How busy can the busiest one be?

Each server's load is a sum of $n$ indicators with mean 1. So the chance that one server gets at least $c$ jobs is at most $e^{-(c\ln c - c + 1)} \le e^{c-1}/c^c$. Now use the union bound over $n$ servers. To make $n \cdot e^{c-1}/c^c$ small, $c$ must satisfy $c^c \approx n^2$, which gives $c$ of order $\ln n / \ln \ln n$.

A simulation with $n = 1{,}000$ had a fullest server of 6 and 363 empty servers. For $n = 10^6$ the fullest had 8. The average is 1 throughout, so the maximum is far above it but grows very slowly. About a fraction $1/e \approx 37$ % of servers get nothing.

The same analysis bounds the **longest chain** in a hash table with $n$ keys and $n$ slots, when hashes are fully random. [[PRB-03.07]] gave only the average; this gives the worst slot.

With many more jobs, the loads even out. With $m = 16 n \ln n$ jobs, the mean load is $16 \ln n$. Then every server stays between half and twice the mean with high probability ([[book:KT:786|KT §13.10 (p. 760)]]). The bigger the mean, the sharper the concentration.

### Example problem E3: how many to sample?

> Estimate the fraction $p$ of marked items in a huge array, to within 0.05, with error at most $10^{-6}$.

Sample $k$ random positions. The count of marked samples is a sum of independent indicators. A standard form of the bound, the Hoeffding inequality, says $P(|\text{fraction} - p| \ge \varepsilon) \le 2e^{-2\varepsilon^2 k}$. Set $2e^{-0.005 k} \le 10^{-6}$, so $k \ge 200 \ln(2 \cdot 10^6) \approx 2{,}902$. The array's size does not appear.

The Hoeffding form is stated here without proof. It is a relative of the Chernoff argument above with a sharper step 3.

### Example problem E4: is quickselect ever slow?

> In [[PRB-03.02]] a pivot is central with chance one half. How likely is it that 100 draws contain 25 or fewer central pivots?

This is the lower side. Treat each draw as an independent trial, central with chance one half. The number of central draws $T$ is then a sum of 100 indicators with $\mu = 50$. To fall to 25 is to fall short by $\delta = 0.5$. The bound is $e^{-50 \cdot 0.25 / 2} = e^{-6.25} \approx 0.0019$.

A central draw shrinks the live range to at most three quarters. Twenty-five of them shrink a range of $n$ by $(3/4)^{25} \approx 0.00075$. So 100 draws finish any range of up to about 1,300 values, except with chance below 0.2 %. The exact chance is far smaller than this bound. The expected-time proof told you the average; this tells you that bad runs are rare.

### Murphy's law

If the events are independent and their chances add up to $\mu$, then the chance that **none** of them happens is at most $e^{-\mu}$. The reason is that $\prod (1 - p_i) \le \prod e^{-p_i} = e^{-\mu}$. So if you expect ten independent things to go wrong, at least one will, except with chance $e^{-10} < 1/22{,}000$. This explains why a tiny per-test risk becomes a certainty over many tests.

### Which bound to use

| You know | Use | Tail shrinks |
|---|---|---|
| only that $T \ge 0$ and its mean | Markov | like $1/c$ |
| mean and variance | Chebyshev | like $1/c^2$ |
| independent parts in $[0,1]$ | Chernoff | exponentially |

### Worked example: few runs, exact numbers

A test errs with chance 0.1, independently each time. How good is a majority of several runs?

| runs | chance that the majority is wrong |
|:---:|:---:|
| 1 | 0.1 |
| 3 | 0.028 |
| 5 | 0.0086 |
| 9 | 0.00089 |
| 15 | 0.000034 |

For three runs: at least two wrong ones, $3 \cdot 0.01 \cdot 0.9 + 0.001 = 0.028$. ✓ Each two further runs divide the error by about three. That is exactly the exponential fall which Chernoff's bound promises, already visible in small numbers.

So for a real program first compute the exact binomial sum if there are few runs. You need the bound when the number of runs is large or unknown, or when a proof is asked for. And do not forget what it all rests on: running the **same** random numbers again gives the same error again.

Independent runs need independent random numbers, so draw new ones each time and never restart the generator with the old seed.

### Where the picture breaks

A "voter" must be bounded between 0 and 1. If one variable can be huge, such as a task that is a thousand times longer, scale it to $[0,1]$, and the bound weakens accordingly. And linked variables, such as items that share a hash, need a different tool.

### Mistakes and misconceptions

> [!watch] Chernoff for variables that depend on each other
> Flip one coin and copy the result a hundred times. The sum is 0 or 100, each with the chance 1/2, although Chernoff would call that impossible. The proof multiplies the factors, and that needs full independence.

> [!watch] Forgetting that each part must lie between 0 and 1
> If each term can be up to 100, a few large ones move the sum a lot, and the bound promises too much. Divide all terms by 100 first. The mean shrinks as well, and the bound becomes weaker, but true.

> [!watch] Treating the bound as the probability
> At 1,000 coins the bound is 600,000 times the truth. It is a ceiling.

> [!watch] The upper formula for a value below the mean
> "At most 30 heads in 100" lies below the mean 50. If you put a negative deviation into the upper formula, the result has no meaning. There is a second formula for the lower side, with a slightly better constant.

> [!watch] A bound for one server used for all
> One server is overloaded with the chance 1/1000. With 1,000 servers you can expect one overloaded server, not almost none. Multiply the bound by the number of servers, and choose the reserve so that the **product** is small.

> [!watch] Expecting concentration for tiny means
> With mean 1, loads of 6 are normal. The bound is strong when the mean is large.

> [!watch] Voting when a single run is usually wrong
> If each run is wrong with the chance 0.6, the majority is wrong more and more often: with many runs almost surely. A vote strengthens what is already more likely. Each run must be right in **more** than half of the cases.

### Check yourself

**1. Compute.** What is the exponent for $c = 2$ and $\mu = 10$?

<details class="answer">
<summary>Plug in</summary>

$(2\ln 2 - 1) \cdot 10 \approx 3.86$, so the bound is about $0.021$.

</details>

**2. True or false.** Chernoff is always sharper than Chebyshev.

<details class="answer">
<summary>Look at 20 coins</summary>

For small means it can be weaker or no better. The advantage appears as the mean grows.

</details>

**3. Explain.** Where does independence enter the proof?

<details class="answer">
<summary>The product</summary>

In one step: the average of a product becomes the product of the averages. That is true for independent values only. Without it the factors cannot be bounded one by one.

</details>

**4. Predict.** What happens to the needed runs if each run errs with chance 0.49?

<details class="answer">
<summary>Near the edge</summary>

It grows enormously, roughly like $1/(0.01)^2$.

</details>

**5. Find the bug.** A solution bounds the chance that any of 1,000 chains exceeds length $c$ using the single-chain bound.

<details class="answer">
<summary>Union bound</summary>

Each of the 1,000 chains can fail, so multiply the bound by 1,000 (union bound).

</details>

**6. Compute.** If expected failures are 5 and independent, bound the chance of none.

<details class="answer">
<summary>Murphy</summary>

$e^{-5} \approx 0.0067$.

</details>

**7. What changes if** you double the number of samples in E3?

<details class="answer">
<summary>Exponent doubles</summary>

The failure bound is squared, divided by the factor 2.

</details>

### Change one thing

Give each server a second random choice and put the job on the less busy of the two. The fullest load then drops to about $\log \log n$, far below $\ln n / \ln \ln n$. This well-known effect is not proved here; try simulating it with the load program and compare.

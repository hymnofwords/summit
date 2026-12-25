---
id: DS-22.03
title: "Count-Min Sketch and heavy hitters"
level: L4
hard: true
prereqs: ["DS-20.01", "PRB-01"]
cues: ["Count-Min Sketch", "CMS", "frequency estimation", "Markov inequality", "heavy hitters", "conservative update", "sublinear space", "stream processing"]
---

> [!story] Counting votes across 5 independent tally sheets
> Suppose a firehose of 10 billion search queries rushes past your server and you want to know how many times `"weather"` appeared—without storing a hash map with 500 million keys. Keep **5 tiny rows** of 2,719 counters each, each using its own hash function. Every query increments 1 counter per row. Collisions can only *inflate* a counter, never shrink it—so taking the **minimum** across the 5 rows strips away most collision noise!

Cormode and Muthukrishnan (2005) invented the **Count-Min Sketch (CMS)**: a $d \times w$ matrix of counters `C[r][c]` (initially `0`) paired with $d$ independent (pairwise-independent / universal) hash functions $h_1, \dots, h_d : U \to \{0, \dots, w - 1\}$.

### Operations (all $O(d)$ time!)

- **`update(x, delta)`** (usually `delta = +1`; for non-negative streams):
  for each row $r = 1 \dots d$: `C[r][h_r(x)] += delta`.
- **`estimate(x)`** (point query):
  $$\hat{f}(x) = \min_{1 \le r \le d} C[r][h_r(x)]$$
- **Merge two sketches** (same $d, w, h_r$): simply add matrices **element-wise**!

### Exact $(\varepsilon, \delta)$ error bound proof (via Markov's inequality!)

Let $N = \sum_{y} f(y)$ be the total count inserted (assuming $f(y) \ge 0$ for all $y$). Set:

$$w = \left\lceil \frac{e}{\varepsilon} \right\rceil \qquad\qquad d = \left\lceil \ln\!\left(\frac{1}{\delta}\right) \right\rceil$$

1. **Never underestimates:** collisions only add non-negative counts, so $C[r][h_r(x)] \ge f(x)$ in every row → **$\hat{f}(x) \ge f(x)$ always!**
2. **Expected collision noise in row $r$:** let $Z_r = C[r][h_r(x)] - f(x) \ge 0$ be the sum of counts of *other* items $y \ne x$ hashing to `h_r(x)`. By pairwise independence ($\Pr[h_r(y) = h_r(x)] \le 1/w$):
   $$E[Z_r] = \sum_{y \ne x} f(y)\,\Pr[h_r(y) = h_r(x)] \le \frac{N}{w} \le \frac{\varepsilon N}{e}$$
3. **Single-row failure probability (Markov's inequality):**
   $$\Pr[Z_r > \varepsilon N] \le \frac{E[Z_r]}{\varepsilon N} \le \frac{\varepsilon N / e}{\varepsilon N} = \frac{1}{e}$$
4. **All $d$ rows fail simultaneously** (taking the `min` fails *only* if *every* row exceeds $f(x) + \varepsilon N$!):
   $$\Pr\!\left[\hat{f}(x) > f(x) + \varepsilon N\right] = \prod_{r=1}^{d} \Pr[Z_r > \varepsilon N] \le \left(\frac{1}{e}\right)^d \le e^{-\ln(1/\delta)} = \delta$$

Therefore, with probability at least **$1 - \delta$**:

$$f(x) \le \hat{f}(x) \le f(x) + \varepsilon N$$

**Total space:** $d \cdot w = O\!\left(\frac{1}{\varepsilon}\ln\frac{1}{\delta}\right)$ counters — **completely independent of $N$ and the number of distinct keys!**

### Practical upgrade: conservative update & heavy hitters

- **Conservative update** (Estan & Varghese, 2002): on `update(x, +1)`, first find `curMin = min_r C[r][h_r(x)]`, and **only increment counters equal to `curMin`** (leaving strictly larger collided counters untouched!). Slashes overestimation error dramatically in skewed Zipfian streams (note: breaks linear deletions/merging slightly if mixed recklessly).
- **Finding top-$k$ heavy hitters:** CMS alone only answers "what is the count of `x`?", not "which keys are biggest?" Pair CMS with a small min-heap of size $k$: on each arriving item `x`, update CMS, query `est = cms.estimate(x)`, and maintain `x` in the top-$k$ heap! (Every true item with $f(x) > \varepsilon N$ rises cleanly to the top.)

> [!watch] Watch out: additive error kills tail queries
> If total stream volume is $N = 10^9$ and $\varepsilon = 0.001$, the error slack is $\varepsilon N = 1{,}000{,}000$. Heavy hitters (occurring $50{,}000{,}000$ times) are estimated accurately to ~2%; a rare item occurring `12` times could return `500,000`! (When exact unbiased estimates with deletions/negative weights are needed, use **Count Sketch**, which multiplies updates by random signs $\pm 1$ and takes the **median** across rows.)

> [!pause] Pause and check
> You want to estimate frequencies with additive error at most $0.1\%$ of total stream volume ($\varepsilon = 0.001$) with $99\%$ confidence ($\delta = 0.01$). What dimensions $(w, d)$ does Count-Min Sketch need, and how many 32-bit counters is that?

<details class="answer">
<summary>Answer</summary>

$w = \lceil e / 0.001 \rceil = \lceil 2718.28 \rceil = \mathbf{2{,}719}$, and $d = \lceil \ln(100) \rceil = \lceil 4.605 \rceil = \mathbf{5}$. Total counters: $5 \times 2{,}719 = 13{,}595$ counters $\approx \mathbf{54.4\text{ KB}}$—whether the stream has 1 million or 1 trillion items!
</details>

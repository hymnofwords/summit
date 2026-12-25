## The 60-second version

Exact sets, counters, and distinct counts require $\Omega(n)$ memory—gigabytes at web scale. By accepting a tiny, **mathematically bounded** error probability, probabilistic sketches answer the same queries in **kilobytes** and merge cleanly across distributed shards.

- **Bloom filter** answers set membership with **zero false negatives** and false-positive rate $p \approx (1 - e^{-kn/m})^k$: optimal $k = \frac{m}{n}\ln 2$ uses **$\approx 1.44 \log_2(1/\varepsilon)$ bits/item** (~9.6 bits/item for 1% FP) ([[DS-22.01]]).
- **Counting Bloom** replaces bits with 4-bit counters to allow **deletion** ($4\times$ space); **Cuckoo filters** store short **fingerprints** in bucketised cuckoo slots (`i2 = i1 ^ hash(fp)`), supporting deletion and beating Bloom space when $\varepsilon < 3\%$ ([[DS-22.02]]).
- **Count-Min Sketch** estimates item frequencies over streams in a $d \times w$ matrix: setting $w = \lceil e/\varepsilon \rceil$ and $d = \lceil \ln(1/\delta) \rceil$ guarantees $f(x) \le \hat{f}(x) \le f(x) + \varepsilon N$ with probability $\ge 1 - \delta$ ([[DS-22.03]]).
- **HyperLogLog (HLL)** estimates distinct counts using the **harmonic mean** of maximum leading-zero runs across $m$ registers: standard error $\approx 1.04/\sqrt{m}$—counting **billions** of unique users within ~1% using **~12 KB** ([[DS-22.04]]).

## Use this when

**Most lookups miss disk/database (SSTables, safe-browsing URLs, weak passwords).** Put a **Bloom filter** in RAM to skip ~99% of guaranteed misses ([[DS-22.01]], [[DS-21.05]]).

**You need approximate membership *with deletions* and low FP rate ($\varepsilon \le 1\%$).** Use a **Cuckoo filter** instead of a Counting Bloom filter ([[DS-22.02]]).

**You want top-$k$ heavy hitters or per-IP packet counts from a giant stream.** Pair a **Count-Min Sketch** with a small min-heap of top candidates ([[DS-22.03]]).

**You need unique visitor counts across 1,000 log shards (`COUNT(DISTINCT user_id)`).** Build one **HyperLogLog** per shard and merge by taking element-wise `max`! ([[DS-22.04]])

**Not this topic:** exact hash tables are in [[DS-20]]; foundational probability/Markov bounds are in [[PRB-01]].

## When you're stuck on a problem like this

1. **Never delete by clearing bits in a standard Bloom filter.** Clearing a bit also breaks other items sharing that bit, introducing *false negatives*! ([[DS-22.01]], [[DS-22.02]])
2. **Double-check natural log ($\ln$) vs $\log_2$ in Bloom sizing.** $m = -\frac{n \ln \varepsilon}{(\ln 2)^2} \approx 1.44 n \log_2(1/\varepsilon)$ ([[DS-22.01]]).
3. **Never delete from a Cuckoo filter unless you *know* the item was inserted.** Deleting an absent key can erase a fingerprint collision belonging to a real item ([[DS-22.02]]).
4. **Watch the error meaning of Count-Min Sketch.** Error is **additive $\varepsilon N$** (fraction of *total stream volume*), not relative to the queried item—rare items get drowned out! ([[DS-22.03]])
5. **Apply small-range correction (linear counting) in HyperLogLog** when many registers are still `0` ([[DS-22.04]]).

### Three small cases

**Sizing a Bloom filter for $10^7$ URLs at $\varepsilon = 1\%$ false positives.** $m \approx 9.585 \times 10^7$ bits $\approx \mathbf{11.4\text{ MB}}$ with $k = 7$ hashes (compared to ~320+ MB for a raw string hash set!) ([[DS-22.01]]).

**A network router monitors $N = 10^9$ packets with $\varepsilon = 0.001, \delta = 0.01$.** Count-Min Sketch uses $w = 2719$, $d = 5$ (~54 KB of 32-bit counters) and guarantees every estimate is within $+10^6$ of true count 99% of the time ([[DS-22.03]]).

**Redis `PFCOUNT` counts 1 billion unique IDs in ~12 KB.** Redis HLL uses $m = 2^{14} = 16{,}384$ 6-bit registers ($16384 \times 6 / 8 = 12$ KB), giving standard error $1.04 / \sqrt{16384} \approx \mathbf{0.81\%}$ ([[DS-22.04]]).

## Cheat card

| Structure | Question answered | Deletable? | Error guarantee | Space (typical) | Mergeable? |
|---|---|---|---|---|---|
| **Bloom filter** | Is $x \in S$? | No | 0% FN, $\varepsilon$ FP | $1.44 \log_2(1/\varepsilon)$ bits/item | Bitwise `OR` |
| **Counting Bloom** | Is $x \in S$? | Yes | 0% FN (barring overflow) | $4\times$ Bloom | Sum counters |
| **Cuckoo filter** | Is $x \in S$? | Yes (if present) | 0% FN, $\varepsilon$ FP | $(\log_2(1/\varepsilon) + 2) / \alpha$ bits/item | Rebuild |
| **Count-Min Sketch** | Frequency $f(x)$? | Yes (with care) | $f(x) \le \hat{f}(x) \le f(x) + \varepsilon N$ w.p. $1-\delta$ | $O(\frac{1}{\varepsilon}\ln\frac{1}{\delta})$ counters | Elementwise `+` |
| **HyperLogLog** | Distinct count $\|S\|$? | No | SE $\approx 1.04 / \sqrt{m}$ | $m$ small 5–6 bit regs | Elementwise `max` |

**The one sentence.** Probabilistic sketches trade a tiny, exact, tunable error budget for orders-of-magnitude less memory and effortless distributed merging.

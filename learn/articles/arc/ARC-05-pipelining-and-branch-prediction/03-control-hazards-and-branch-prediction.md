---
id: ARC-05.03
title: "Control hazards and branch prediction"
level: L4
hard: true
prereqs: ["ARC-05.02"]
cues: ["control hazard", "branch prediction", "branch penalty", "pipeline flush", "1-bit predictor", "2-bit saturating counter", "BTB", "branch target buffer", "BHT", "correlating predictor", "gshare", "return address stack", "RAS", "BTFNT"]
---

> [!story] Guessing the fork in the highway
> Driving at 120 km/h, you reach a fork whose signpost is hidden around the bend. Stopping dead at every fork guarantees you never take the wrong turn, yet ruins your trip. Instead, you remember which way you drove yesterday and keep moving at full speed—if you guess right (95%+ of the time!), you lose zero seconds; if wrong, you slam the brakes, reverse, and take the right exit.

Roughly **1 in every 5–6 instructions** in typical integer code is a branch or jump. Until the branch finishes evaluating, Fetch does not know what address to fetch next—creating a **control hazard**.

### The cost of mispredicting (flush penalty)

Suppose a branch resolves in `EX` (cycle 3) in a 5-stage pipeline. While it moves through `ID` and `EX`, Fetch has already pulled in **two** sequential instructions (`PC+4`, `PC+8`). If the branch turns out to be **taken**, those two wrong-path instructions must be **flushed** (converted to harmless bubbles), costing **2 wasted cycles**.

On modern high-frequency CPUs with 14–20 pipeline stages between Fetch and Branch Execute, a single misprediction throws away **14–20 cycles**—and across an out-of-order 4-wide machine, up to **60–80 instruction slots**!

#### Worked CPI impact

Suppose 20% of instructions are branches and each misprediction flushes 15 cycles:
- At **80% accuracy** (20% mispredict): $\text{CPI}_{\text{extra}} = 0.20 \times 0.20 \times 15 = +0.60$ cycles/inst!
- At **98% accuracy** (2% mispredict): $\text{CPI}_{\text{extra}} = 0.20 \times 0.02 \times 15 = +0.06$ cycles/inst!

Going from 80% to 98% accuracy is often worth more than doubling the cache size.

### Static prediction (no runtime history)

- **Always Not-Taken**: just keep fetching `PC + 4`; zero hardware needed. Flush if taken.
- **Backward Taken, Forward Not-Taken (BTFNT)**: loop back-edges jump backward (taken most iterations); forward `if`-skips jump ahead (often not taken). Simple and surprisingly effective (~65–70% accurate).
- **Delayed branch** (historic MIPS/SPARC): always execute the 1 instruction right after the branch regardless of outcome; compilers fill it with useful work. Fallen out of favour because it complicates superscalar wide-issue CPUs.

### Dynamic branch prediction: saturating counters

Dynamic predictors remember past outcomes indexed by the low bits of the branch `PC` in a **Branch History Table (BHT)** (or Pattern History Table, `PHT`).

#### 1-bit predictor (and why loops hurt it)

A 1-bit entry simply predicts "same as last time." Consider a loop running 10 times (`T, T, T, T, T, T, T, T, T, N`), entered repeatedly:
- Exit iteration mispredicts (expected `T`, got `N`, flips state to `N`).
- Next time the loop is entered, iteration 1 **also mispredicts** (expected `N`, got `T`, flips back to `T`)!
- That's **2 mispredictions per loop execution** (80% on a 10-iteration loop).

#### 2-bit saturating counter (the classic fix)

Use four states so **two consecutive surprises** are required to reverse the prediction:

```text
  [00: Strongly Not-Taken] <--N-- [01: Weakly Not-Taken] <--N-- [10: Weakly Taken] <--N-- [11: Strongly Taken]
            | --T-->                       | --T-->                    | --T-->                   | (saturates at 11)
```

In our 10-iteration loop, starting at `11` (`ST`): the exit `N` drops to `10` (`WT`)—one misprediction—so on the next loop entry it **still predicts `T`** and returns to `11`! Mispredictions drop in half (90% accuracy on the same loop).

### Knowing *where* to jump: BTB and RAS

A BHT only answers **taken or not taken** (1 bit). In the `IF` stage, we haven't even decoded the branch yet to know the target address!

- **Branch Target Buffer (BTB)**: a small cache indexed by `PC` that stores the predicted **target address** (and instruction type). On a BTB hit predicted taken, Fetch redirects immediately on the very next cycle—**zero bubble**!
- **Return Address Stack (RAS)**: function `ret` instructions jump to *different* callers every time, ruining a BTB. A small hardware stack pushes `PC + len` on every `call` and pops it on every `ret`, hitting **~99%+ accuracy** for returns.

### Correlating predictors, `gshare`, and TAGE

Many branches depend on **previous** branches:
```pseudo
if (a == 0) ...   // B1
if (a == 2) ...   // B2 (if B1 was taken, B2 CANNOT be taken!)
```

- **Local history**: tracks each branch's own recent `k`-bit outcome shift register.
- **Global history (`GHR`)**: a single shift register recording the outcomes of the last `k` branches anywhere in the program.
- **`gshare`**: XORs the branch `PC` with `GHR` to index a table of 2-bit counters—cheap, spreads entries evenly, and captures correlations across `if`/`else` chains.
- **TAGE (TAgged GEometric history length)**: the champion design in modern high-end CPUs. Multiple tagged predictor tables inspect exponentially increasing history lengths (e.g., 4, 16, 64, 256 branches) and use the longest matching entry, achieving **>99% accuracy** on complex real-world code!

### Common mistakes

> [!watch] Confusing BHT with BTB
> **BHT** predicts *direction* (taken vs not-taken). **BTB** supplies the *destination address* so Fetch doesn't wait for Decode/Execute to compute it.

> [!watch] Expecting good prediction on random data
> No predictor can beat 50% on truly random `rand() % 2` branches! Use branchless selection (`cmov`, arithmetic/bit masks) or sort/partition the input first.

### Check yourself

<details class="answer">
<summary>A branch executes repeatedly with pattern `T, T, T, N, T, T, T, N, ...`. Compare steady-state accuracy of a 1-bit vs 2-bit saturating counter.</summary>

- **1-bit**: flips on every `N` (mispredicts `N`) and again on the next `T` (mispredicts `T`). **2 misses per 4 = 50% accuracy**.
- **2-bit** (starting at `11`): `T` stays `11` (hit), `T` stays `11` (hit), `T` stays `11` (hit), `N` drops to `10` (miss), next `T` returns to `11` (hit!). **1 miss per 4 = 75% accuracy**.
</details>

<details class="answer">
<summary>Why does a Return Address Stack (RAS) dramatically beat a BTB for function `ret` instructions?</summary>

A helper function called from 50 call sites has 50 different return targets. A BTB only remembers the *most recent* target, whereas a hardware stack mirrors the exact LIFO call chain.
</details>

---
id: TOC-06.03
title: "Randomised classes: BPP, RP and ZPP"
level: L6
hard: true
prereqs: ["TOC-06.01", "PRB-01"]
cues: ["BPP", "RP", "co-RP", "ZPP", "Monte Carlo algorithm", "Las Vegas algorithm", "error amplification", "Chernoff bound", "polynomial identity testing", "derandomisation", "BPP vs P"]
---

> [!story] Flipping coins to check an enormous equation
> Suppose someone hands you two giant arithmetic circuits representing polynomials of degree $d$ over a huge field, and asks whether they compute the exact same polynomial. Expanding both symbolically could produce exponentially many terms. Instead, plug in a **random** point $r$ and evaluate both! By the Schwartz–Zippel lemma, if the polynomials differ, they disagree with probability at least $1 - d/|\mathbb{F}|$.

Giving a polynomial-time Turing machine access to a fair random coin tape creates **probabilistic complexity classes**—and leads to some of the fastest, simplest algorithms in practice (like Miller–Rabin primality testing, Freivalds' matrix-product check, and polynomial identity testing).

### The three classic randomised classes

Let $M$ be a probabilistic polynomial-time TM (it makes random coin flips and runs in $O(n^k)$ time along *every* path). Compare the acceptance probabilities for $x \in L$ vs $x \notin L$:

| class | if $x \in L$ | if $x \notin L$ | error type |
|---|---|---|---|
| **$\mathbf{RP}$** (Randomised P) | $\Pr[\text{accept}] \ge 1/2$ | $\Pr[\text{accept}] = 0$ | one-sided (no false positives) |
| **$\mathbf{coRP}$** | $\Pr[\text{accept}] = 1$ | $\Pr[\text{accept}] \le 1/2$ | one-sided (no false negatives) |
| **$\mathbf{BPP}$** (Bounded-error Probabilistic P) | $\Pr[\text{accept}] \ge 2/3$ | $\Pr[\text{accept}] \le 1/3$ | two-sided (Monte Carlo) |
| **$\mathbf{ZPP}$** (Zero-error Probabilistic P) | always exact! | always exact! | zero error, expected poly-time (Las Vegas) |

Notice **`ZPP = RP ∩ coRP`**!
- Given an $\mathbf{RP}$ algorithm $A$ and a $\mathbf{coRP}$ algorithm $B$, repeatedly run both until either $A$ accepts (definitely YES) or $B$ rejects (definitely NO). Each round succeeds with probability $\ge 1/2$, so expected rounds $\le 2$ (geometric distribution)!
- Conversely, given a Las Vegas algorithm with expected time $T(n)$, run it for at most $2T(n)$ steps; by **Markov's inequality** ([[PRB-01]]), it finishes with probability $\ge 1/2$. If it times out, output NO (giving $\mathbf{RP}$) or YES (giving $\mathbf{coRP}$).

### Error amplification: turning tiny bias into astronomical certainty

The constants $1/2$ (for $\mathbf{RP}$) and $2/3, 1/3$ (for $\mathbf{BPP}$) are completely arbitrary—any inverse-polynomial gap works!

- **Amplifying $\mathbf{RP}$:** Run $M(x)$ independently $k$ times; accept if *any* run accepts. False negatives shrink to:
  $$\Pr[\text{all } k \text{ miss a YES}] \le \left(\frac{1}{2}\right)^k = 2^{-k}$$
  False positives remain strictly **$0$**! Setting $k = 100$ makes error $< 10^{-30}$, smaller than a cosmic ray flipping a CPU bit.
- **Amplifying $\mathbf{BPP}$:** Run $M(x)$ independently $k$ times and take the **majority vote**. Let $X_i \in \{0, 1\}$ indicate whether run $i$ got the right answer ($\mathbb{E}[X_i] \ge 2/3$). By the **Chernoff bound** (or Hoeffding's inequality):
  $$\Pr\left[\sum_{i=1}^k X_i \le \frac{k}{2}\right] \le e^{-k/18}$$
  So error decays **exponentially** in $k$! Even a tiny gap $1/2 + 1/n^c$ amplifies to $1 - 2^{-n}$ in polynomial time!

### Where do $\mathbf{RP}, \mathbf{ZPP}, \mathbf{BPP}$ sit?

$$\mathbf{P} \subseteq \mathbf{ZPP} \subseteq \mathbf{RP} \subseteq \mathbf{BPP} \subseteq \mathbf{PSPACE}$$

Also $\mathbf{RP} \subseteq \mathbf{NP}$ (a lucky sequence of coin flips that makes $M$ accept serves as a valid NP certificate!). Whether $\mathbf{BPP} \subseteq \mathbf{NP}$ is open, though the **Sipser–Gács–Lautemann theorem** proves $\mathbf{BPP} \subseteq \mathbf{\Sigma_2^p \cap \Pi_2^p}$ (the second level of the polynomial hierarchy).

What about **$\mathbf{P}$ vs $\mathbf{BPP}$**? Most complexity theorists actually conjecture **$\mathbf{BPP} = \mathbf{P}$**! Under plausible circuit-hardness assumptions (Impagliazzo–Wigderson), pseudorandom generators can **derandomise** every $\mathbf{BPP}$ algorithm into deterministic polynomial time. (For example, `PRIMES` sat in $\mathbf{coRP}$ via Miller–Rabin for decades before AKS placed it unconditionally in $\mathbf{P}$ in 2002!)

*(Note also **$\mathbf{PP}$**, where $\Pr[\text{accept}] > 1/2$ with no constant gap—exponentially weaker gap means you can't amplify, and $\mathbf{PP}$ contains all of $\mathbf{NP}$!)*

> [!pause] Check your understanding
> If a $\mathbf{BPP}$ algorithm is correct with probability $2/3$ on every input, roughly how many independent runs and majority vote do you need to push error below $e^{-10}$ (about $0.000045$)?
>
> <details class="answer">
> <summary>Show answer</summary>
> Using the Hoeffding/Chernoff bound $e^{-k/18} \le e^{-10}$ gives $k \ge 180$ runs (an exact binomial tail calculation actually gives a bit less, around $k \approx 100$–$120$). Notice $k$ is a constant completely independent of input size $n$!
> </details>

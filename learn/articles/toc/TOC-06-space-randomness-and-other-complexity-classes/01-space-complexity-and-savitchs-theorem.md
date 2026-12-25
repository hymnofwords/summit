---
id: TOC-06.01
title: "Space complexity and Savitch's theorem"
level: L5
hard: false
prereqs: ["TOC-05.01"]
cues: ["PSPACE", "NPSPACE", "SPACE(f(n))", "NSPACE(f(n))", "Savitch theorem", "CAN-YIELD", "space vs time", "configuration graph", "space hierarchy theorem"]
---

> [!story] Time flies, memory recycles
> If an algorithm takes $2^n$ time, you must wait until the universe ends. If an algorithm needs only $n$ bytes of memory, it can run $2^n$ different trials one after another by wiping its scratchpad clean between trials! Because **space is reusable**, space complexity behaves very differently from time complexity.

![Complexity class inclusion chain from L through NL, P, NP, PSPACE to EXPTIME](img/overview.svg)

### Defining space complexity

For a deterministic TM $M$ that halts on all inputs, let its space complexity be the maximum number of tape cells it scans on any input of length $n$. Define:

- $\mathbf{SPACE}(f(n))$: languages decided by a deterministic TM in $O(f(n))$ space.
- $\mathbf{NSPACE}(f(n))$: languages decided by a nondeterministic TM in $O(f(n))$ space along every branch.

Then:

$$\mathbf{PSPACE} = \bigcup_{k=0}^{\infty} \mathbf{SPACE}(n^k), \qquad \mathbf{NPSPACE} = \bigcup_{k=0}^{\infty} \mathbf{NSPACE}(n^k)$$

*(When studying sublinear space such as $O(\log n)$, give the machine a **read-only input tape** and a separate read/write **work tape**, counting only cells scanned on the work tape.)*

### Fundamental relationships with time

1. **$\mathbf{TIME}(f(n)) \subseteq \mathbf{SPACE}(f(n))$:** A machine can visit at most one new tape cell per step, so $\mathbf{P} \subseteq \mathbf{PSPACE}$.
2. **$\mathbf{NP} \subseteq \mathbf{PSPACE}$:** To decide a language in $\mathbf{NP}$, loop over all polynomial-length certificates $c$, reusing the *same* polynomial space to run the verifier on each candidate!
3. **$\mathbf{SPACE}(f(n)) \subseteq \mathbf{TIME}(2^{O(f(n))})$** (for $f(n) \ge \log n$): A TM with $f(n)$ work cells, $|Q|$ states, and $|\Gamma|$ tape symbols has at most:
   $$|Q| \cdot n \cdot f(n) \cdot |\Gamma|^{f(n)} = 2^{O(f(n))}$$
   distinct configurations (factor $n$ for the input head position, $f(n)$ for the work head position). If a halting machine runs longer than this count, it must repeat a configuration and loop forever! Therefore $\mathbf{PSPACE} \subseteq \mathbf{EXP}$.

### Savitch's theorem (1970)

For time, simulating nondeterminism deterministically seems to cost an exponential blow-up ($\mathbf{P}$ vs $\mathbf{NP}$). For **space**, Walter Savitch proved the blow-up is only **quadratic**!

**Theorem (Savitch).** For any space-constructible function $f(n) \ge \log n$:

$$\mathbf{NSPACE}(f(n)) \subseteq \mathbf{SPACE}(f(n)^2)$$

**Proof (`CANYIELD` divide-and-conquer).** Let $N$ be an NTM deciding $A$ in $f(n)$ space. On input $w$ of length $n$, $N$ has at most $2^{c \cdot f(n)}$ configurations, so if an accepting path exists from start configuration $c_{\text{start}}$ to (unique) accepting configuration $c_{\text{acc}}$, it has length at most $2^{d \cdot f(n)}$.

Write a recursive deterministic procedure `CANYIELD(c1, c2, t)` that tests whether $N$ can go from configuration $c_1$ to configuration $c_2$ in **at most $t$ steps**:

```pseudo
function CANYIELD(c1, c2, t):
    if t == 0:
        return (c1 == c2)
    if t == 1:
        return (c1 == c2) or (c1 yields c2 in 1 step of N)
    for every possible intermediate configuration c_mid of size O(f(n)):
        if CANYIELD(c1, c_mid, ceil(t/2)) and CANYIELD(c2_from=c_mid, c2, floor(t/2)):
            return true
    return false
```

*(Note the second call passes `(c_mid, c2, floor(t/2))`.)*

**Crucial space analysis.** Each level of recursion **cuts $t$ in half**! Starting from $t = 2^{d \cdot f(n)}$, the maximum recursion depth is $\log_2 t = d \cdot f(n) = O(f(n))$. At each stack frame, we store `(c1, c2, t, c_mid)`, taking $O(f(n))$ space—and we **reuse** the same work space for both recursive calls sequentially! Therefore total space is:

$$O(f(n)) \text{ frames} \times O(f(n)) \text{ space/frame} = O(f(n)^2)$$

### Corollary: $\mathbf{PSPACE} = \mathbf{NPSPACE}$

Squaring a polynomial produces another polynomial! Thus **$\mathbf{PSPACE} = \mathbf{NPSPACE}$**. (And since $\mathbf{PSPACE}$ is closed under complement, $\mathbf{PSPACE} = \mathbf{coNPSPACE}$ too.)

Note the cost in *time*: trying every `c_mid` gives runtime $2^{O(f(n)^2)}$—far too slow to resolve $\mathbf{P}$ vs $\mathbf{NP}$!

> [!pause] Check your understanding
> Apply Savitch's theorem to $\mathbf{NL} = \mathbf{NSPACE}(\log n)$. What deterministic space bound does it give for directed `PATH`?
>
> <details class="answer">
> <summary>Show answer</summary>
> $O(\log^2 n)$ deterministic space! (Whether $\mathbf{L} = \mathbf{NL}$—i.e. whether that square can be removed—remains a famous open problem, though for *undirected* graphs Reingold proved in 2004 that `USTCON` $\in \mathbf{L}$!)
> </details>

---
id: ADV-03.02
title: "Proofs about graphs: isomorphism and Hamiltonian cycles"
level: L5
hard: false
prereqs: []
cues: ["graph isomorphism", "Hamiltonian cycle", "permutation", "NP proof", "cut-and-choose"]
---

### Graph Isomorphism ZKP (Goldreich, Micali, Wigderson, 1986)

Peggy knows a secret vertex permutation $\pi$ that maps graph $G_0$ onto graph $G_1$ ($G_1 = \pi(G_0)$). She wants to prove $G_0 \cong G_1$ **without revealing $\pi$**:

1. **Commit:** Peggy picks a **fresh random permutation $\sigma$** and sends the scrambled graph $H = \sigma(G_0)$.
2. **Challenge:** Victor flips a coin **$b \in \{0, 1\}$**:
   - If `b = 0`: *"Show me the isomorphism between $H$ and $G_0$!"* → Peggy sends **$\sigma$**.
   - If `b = 1`: *"Show me the isomorphism between $H$ and $G_1$!"* → Peggy sends **$\sigma \circ \pi^{-1}$**!
3. **Verify:** Victor checks the returned permutation maps $G_b$ identically onto $H$!

- **Why ZERO knowledge?** Both $\sigma$ and $\sigma \circ \pi^{-1}$ are **uniformly random permutations**—Victor learns nothing about $\pi$!
- **Why Sound?** If $G_0 \not\cong G_1$, $H$ cannot be isomorphic to both simultaneously, so Peggy fails with probability **$\ge 1/2$** per round!

### Blum's Hamiltonian Cycle ZKP (1986)
Peggy knows a secret Hamiltonian cycle $C$ visiting every vertex of graph $G$ exactly once:
1. Peggy picks a random permutation $\pi$, computes $H = \pi(G)$, and commits to every entry of $H$'s **adjacency matrix** individually!
2. Victor flips coin $b \in \{0, 1\}$:
   - **`b = 0`:** Open the **entire matrix** and reveal $\pi$ (proves $H$ is genuinely isomorphic to $G$, revealing *zero* about the cycle!).
   - **`b = 1`:** Open **ONLY the $n$ edges** forming $\pi(C)$ (proves $H$ has a valid cycle—just a random relabeled loop, revealing *zero* about $G$'s mapping!).

### Comparing soundness, privacy, and cost

Notice the subtle difference between the two protocols:
- **Graph Isomorphism (`GI`)** is **not known to be NP-complete**—it requires **zero commitments** (the scrambled graph $H$ itself is sent in the clear!) and has a **perfect zero-knowledge simulator**: a simulator picks random $b' \in \{0, 1\}$, picks random $\tau$, sets $H = \tau(G_{b'})$, and answers correctly whenever Victor happens to ask for $b'$ (50% hit rate; rewind on mismatch!).
- **Hamiltonian Cycle (`HC`)** *is* **NP-complete**—which means *any* NP statement can be reduced to an HC proof! It needs **computationally hiding, binding commitments** for every cell of the $n \times n$ adjacency matrix ($n^2$ commitments per round).

| Property | Graph Isomorphism (GMW) | Hamiltonian Cycle (Blum) | Graph 3-Coloring (GMW) |
|---|---|---|---|
| Problem class | In `NP`, likely not NP-complete | **NP-complete** | **NP-complete** |
| Commitments per round | None | $n^2$ matrix entries | $|V|$ vertices |
| Soundness error / round | $1/2$ | $1/2$ | $1 - 1/|E|$ |
| Rounds for $2^{-80}$ error | **80** | **80** | $\approx 56 \cdot |E|$ |
| Zero-knowledge type | Perfect (unconditional!) | Computational (via commitment) | Computational (via commitment) |

### Mini Python demo: one round of Graph Isomorphism ZKP

```python
# For learning only: demonstrates one round of Graph Isomorphism ZKP on a 4-vertex graph.
import random

def permute_graph(edges, perm):
    return sorted((min(perm[u], perm[v]), max(perm[u], perm[v])) for u, v in edges)

def compose(p1, p2):
    # (p1 o p2)(i) = p1[p2[i]]
    return [p1[x] for x in p2]

def inverse(p):
    inv = [0] * len(p)
    for i, x in enumerate(p):
        inv[x] = i
    return inv

G0 = [(0, 1), (1, 2), (2, 3), (3, 0), (0, 2)]  # square with diagonal
pi = [2, 0, 3, 1]                               # Peggy's secret isomorphism
G1 = permute_graph(G0, pi)

# Round 1: Peggy commits to H = sigma(G0)
sigma = [1, 3, 2, 0]
H = permute_graph(G0, sigma)

for b in (0, 1):
    resp = sigma if b == 0 else compose(sigma, inverse(pi))
    base = G0 if b == 0 else G1
    print(f"Challenge b={b}: resp maps G{b} -> H? {permute_graph(base, resp) == H}")
```

```output
Challenge b=0: resp maps G0 -> H? True
Challenge b=1: resp maps G1 -> H? True
```

*(Note the trap in Hamiltonian Cycle: Peggy must commit to **both** the `1`-entries and `0`-entries of $H$'s adjacency matrix with fresh random nonces. If she forgets nonces, Victor sees which entries are `0` vs `1` immediately, breaking zero-knowledge on the spot!)*

### Check yourself

<details class="answer">
<summary>In Graph Isomorphism ZKP, why can't a cheating Peggy pass both `b=0` and `b=1` challenges on the same committed graph $H$?</summary>

If she could produce $\tau_0$ mapping $G_0 \to H$ AND $\tau_1$ mapping $G_1 \to H$, then $\tau_1^{-1} \circ \tau_0$ would be an isomorphism between $G_0$ and $G_1$—contradicting that they are non-isomorphic!
</details>

<details class="answer">
<summary>Why does Blum's Hamiltonian Cycle proof need far fewer rounds than GMW's 3-Coloring proof to reach $2^{-80}$ soundness?</summary>

Blum's challenge is binary (`b=0` or `b=1`), catching a cheater with probability at least $1/2$ per round ($80$ rounds for $2^{-80}$). GMW 3-Coloring checks only one edge out of $|E|$, catching a cheater with probability at least $1/|E|$ per round—requiring roughly $56 \cdot |E|$ rounds!
</details>

---
id: ADV-01.01
title: "Commitment schemes: hash and Pedersen (hiding vs binding)"
level: L4
hard: false
prereqs: []
cues: ["commitment scheme", "Pedersen commitment", "hiding", "binding", "blinding factor", "homomorphic commitment"]
---

> [!picture] A sealed envelope on the table
> Before guessing the outcome of a race, Alice writes her prediction on paper, seals it in an opaque envelope, and slides it onto the table. After the race, she opens it. Nobody could read it early (**hiding**), and Alice couldn't swap the paper inside (**binding**).

### Two security properties (and why both can't be perfect!)

![Commit-then-reveal fair coin-flipping sequence diagram between Alice and Bob exchanging hashes before opening](img/overview.svg)

1. **Hiding:** From commitment $C$ alone, Bob learns **nothing** about message $m$.
2. **Binding:** Alice cannot find two distinct messages $m_1 \neq m_2$ (with openings $r_1, r_2$) that open the **same** commitment $C$.

**Theorem:** **No commitment scheme can be simultaneously *information-theoretically (perfectly)* hiding AND *perfectly* binding!**
- If it is **perfectly hiding**, infinitely many `(m', r')` openings map to the same $C$—so a computationally unbounded Alice *could* find an alternate opening!
- If it is **perfectly binding**, each $C$ locks in a unique $m$—so an unbounded Bob *could* brute-force $m$ from $C$!

### 1. Hash commitment: $C = H(m \parallel r)$
- **Commit:** Pick a **fresh 256-bit random salt/blinding factor $r$** and send $C = \text{SHA-256}(m \parallel r)$.
- **Open:** Reveal `(m, r)`; Bob recomputes the hash and verifies!
- **Fatal beginner bug:** **Skipping `r`!** For low-entropy messages (`"rock"`, `"paper"`, `"scissors"`, `"YES"`, `"NO"`), Bob simply hashes all candidates and reads Alice's choice instantly!

### 2. Pedersen commitment: $C = g^m \cdot h^r \bmod p$
Pick prime-order-$q$ group $G$ and two independent generators $g, h$ (**nobody** may know $\log_g h$—derive $h = \text{hashToGroup}(g)$!).
- **Commit:** Pick random $r \in \mathbb{Z}_q$; compute $C = g^m h^r$.
- **Perfectly hiding!** For *every* $m$, $g^m h^r$ is **uniformly random** in $G$—even an all-powerful quantum computer learns **zero bits** about $m$!
- **Computationally binding:** Opening $C$ as *both* $(m_1, r_1)$ and $(m_2, r_2)$ yields:
  $$g^{m_1} h^{r_1} = g^{m_2} h^{r_2} \implies \log_g h = (m_1 - m_2)(r_2 - r_1)^{-1} \bmod q$$
  solving the **discrete logarithm**!
- **Bonus — Additively homomorphic!**
  $$\text{Com}(m_1, r_1) \cdot \text{Com}(m_2, r_2) = g^{m_1 + m_2} h^{r_1 + r_2} = \text{Com}(m_1 + m_2, r_1 + r_2)!$$
  *(Powers confidential transactions, Bulletproofs, and Feldman/Pedersen VSS!)*

### Working Pedersen commitment + breaking a saltless hash in Python

```python
# For learning only: Pedersen homomorphic commitment + breaking unsalted hash commitment.
import hashlib, secrets

# 1. Breaking unsalted hash commitment on small domain:
c_bad = hashlib.sha256(b"scissors").hexdigest()
guess = next(m for m in [b"rock", b"paper", b"scissors"] if hashlib.sha256(m).hexdigest() == c_bad)
print("Broke unsalted commitment immediately:", guess.decode())

# 2. Pedersen commitment (homomorphic addition!):
p, q, g = 1019, 509, 4
# In real life, derive h via hash-to-curve so NOBODY knows log_g(h)!
h = pow(g, 377, p)  # demo only

def pedersen_commit(m, r=None):
    if r is None:
        r = secrets.randbelow(q)
    return (pow(g, m % q, p) * pow(h, r % q, p)) % p, r

c1, r1 = pedersen_commit(25)
c2, r2 = pedersen_commit(17)
c_sum = (c1 * c2) % p
# Check c_sum opens to (25 + 17) = 42 with blinding factor (r1 + r2) mod q!
c_check, _ = pedersen_commit(42, (r1 + r2) % q)
print("Pedersen homomorphic sum matches Com(42, r1+r2):", c_sum == c_check)
```

```output
Broke unsalted commitment immediately: scissors
Pedersen homomorphic sum matches Com(42, r1+r2): True
```

### Check yourself

<details class="answer">
<summary>Why does Pedersen commitment stay perfectly hiding even against an attacker with infinite computing power?</summary>

Because $h^r$ ranges uniformly over the entire prime-order subgroup $G$ as $r$ varies over $\mathbb{Z}_q$. Multiplying any fixed $g^m$ by a uniform group element yields an identically uniform distribution—revealing **zero statistical information** about $m$.
</details>

<details class="answer">
<summary>What happens to a Pedersen commitment if the setup authority secretly keeps $d = \log_g h$?</summary>

They break **binding** completely! To re-open $C = g^m h^r$ to *any* fake message $m'$, they simply compute $r' = r + (m - m') d^{-1} \bmod q$, satisfying $g^{m'} h^{r'} = g^m h^r = C$!
</details>

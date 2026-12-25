---
id: ADV-05.01
title: "Oblivious transfer and OT extension"
level: L6
hard: false
prereqs: []
cues: ["oblivious transfer", "OT extension", "IKNP", "Beaver", "MPC building block"]
---

As introduced in [[ADV-01.05]], **1-out-of-2 Oblivious Transfer (`OT`)** lets Bob retrieve $m_b$ from Alice's $(m_0, m_1)$ without learning $m_{1-b}$ and without Alice learning $b$.

![Yao garbled circuit AND gate with shuffled encrypted truth table and 1-out-of-2 Oblivious Transfer for Bob's input wire label](img/overview.svg)

**The performance wall:** Public-key `OT` (using Diffie–Hellman or elliptic curves) takes ~milliseconds—fine for 100 inputs, catastrophic if a garbled/GMW circuit needs **100 million `OT`s**!

**OT Extension (Beaver 1996; IKNP 2003):** Run just **128 real public-key "base `OT`s"**, then expand them using **pure symmetric hashing / AES** into **tens of millions of `OT`s per second**! That single breakthrough turned MPC from a theoretical curiosity into blazing real-world software!

### Concrete base OT: Chou–Orlandi (2015)

In a prime-order group $G$ with generator $g$ (e.g., `ristretto255`), Alice has messages $(m_0, m_1)$ and Bob has choice bit $b \in \{0, 1\}$:

1. **Alice** picks secret scalar $a$, computes $A = g^a$, and sends $A$ to Bob.
2. **Bob** picks secret scalar $c$, and sends:
   - $B = g^c$ if `b = 0`, or
   - $B = A \cdot g^c$ if `b = 1`.
3. **Alice** derives **two** symmetric keys using a hash function $H$:
   - $k_0 = H(B^a)$
   - $k_1 = H((B \cdot A^{-1})^a)$
   She sends ciphertexts $e_0 = \text{Enc}_{k_0}(m_0)$ and $e_1 = \text{Enc}_{k_1}(m_1)$!
4. **Bob** computes $k_b = H(A^c)$ and decrypts $e_b$ to get $m_b$:
   - If `b = 0`, $B^a = g^{ac} = A^c \implies k_0$ matches!
   - If `b = 1`, $(B \cdot A^{-1})^a = (g^c)^a = A^c \implies k_1$ matches!
   - For the **other** message, Bob would need $(g^{ac} \cdot g^{\pm a^2})$, which requires breaking **CDH**! And Alice cannot tell whether $B$ was shifted by $A$ because $c$ is uniform!

### How IKNP OT extension multiplies 128 OTs into $m$ OTs

Think of a **matrix transpose**! Suppose Alice wants to send $m$ pairs of messages (e.g., $m = 1{,}000{,}000$) using only $\kappa = 128$ base OTs:

1. **Reversed roles for base OTs:** Alice picks a random 128-bit secret vector $s \in \{0, 1\}^{128}$. Bob picks two random $m \times 128$ bit matrices $T$ and $U = T \oplus (r \cdot \mathbf{1}^T)$, where $r \in \{0, 1\}^m$ holds Bob's choice bits!
2. **128 base OTs:** For each column $j \in \{0, \dots, 127\}$, Alice plays the *receiver* with choice bit $s_j$ to receive column $Q_j = T_j$ (if $s_j = 0$) or $Q_j = U_j = T_j \oplus r$ (if $s_j = 1$).
3. **Row view (magic!):** For every single row $i \in \{1, \dots, m\}$, Alice's row $q_i$ and Bob's row $t_i$ satisfy:
   $$q_i = t_i \oplus (r_i \cdot s)$$
   - If Bob chose $r_i = 0$: Alice holds $q_i = t_i$.
   - If Bob chose $r_i = 1$: Alice holds $q_i = t_i \oplus s$, so $q_i \oplus s = t_i$!
4. **Mask & send:** Alice encrypts $m_{i,0}$ with $H(i, q_i)$ and $m_{i,1}$ with $H(i, q_i \oplus s)$. Bob decrypts **only** $m_{i, r_i}$ using $H(i, t_i)$!

| Metric (1,000,000 OTs) | Naive DH base OTs | IKNP OT extension |
|---|---|---|
| Public-key exponentiations | 2,000,000+ | **128** (one-time setup) |
| Symmetric ops (SHA-256 / AES) | ~2,000,000 | ~2,000,000 + bit transpose |
| Typical wall-clock time | ~100–300 seconds | **~50 milliseconds** (~1,000×+ faster!) |

*(Modern **Silent OT / Pseudorandom Correlation Generators** shrink communication overhead dramatically further by expanding tiny correlated seeds using LPN assumptions!)*

### Working Chou–Orlandi 1-out-of-2 OT in Python

```python
# For learning only: tiny DH-based 1-out-of-2 Oblivious Transfer (Chou-Orlandi style).
import hashlib, secrets

p, q, g = 1019, 509, 4
def kdf(x: int) -> bytes:
    return hashlib.sha256(str(x).encode()).digest()[:16]

def xor_bytes(a: bytes, b: bytes) -> bytes:
    return bytes(x ^ y for x, y in zip(a, b))

m0, m1 = b"SECRET_OPTION_0!", b"SECRET_OPTION_1!"
choice = 1  # Bob wants m1

# Step 1: Alice sends A = g^a
a = secrets.randbelow(q - 1) + 1
A = pow(g, a, p)

# Step 2: Bob sends B = g^c (if 0) or A * g^c (if 1)
c = secrets.randbelow(q - 1) + 1
B = pow(g, c, p) if choice == 0 else (A * pow(g, c, p)) % p

# Step 3: Alice computes both keys & sends encrypted pair
k0 = kdf(pow(B, a, p))
k1 = kdf(pow((B * pow(A, -1, p)) % p, a, p))
e0, e1 = xor_bytes(m0, k0), xor_bytes(m1, k1)

# Step 4: Bob derives only k_choice = H(A^c)
kb = kdf(pow(A, c, p))
recovered = xor_bytes(e1 if choice == 1 else e0, kb)
print("Bob chose:", choice, "| Recovered:", recovered)
```

```output
Bob chose: 1 | Recovered: b'SECRET_OPTION_1!'
```

### Check yourself

<details class="answer">
<summary>What bottleneck did IKNP OT extension eliminate for practical MPC?</summary>

It replaced millions of slow public-key operations with just **128 base OTs** plus cheap symmetric hashing/AES calls—multiplying OT throughput by orders of magnitude.
</details>

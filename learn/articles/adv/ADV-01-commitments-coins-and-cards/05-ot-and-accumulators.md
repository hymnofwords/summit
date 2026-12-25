---
id: ADV-01.05
title: "Oblivious transfer (1-out-of-2 OT) and accumulators"
level: L6
hard: true
prereqs: []
cues: ["oblivious transfer", "1-out-of-2 OT", "Chou-Orlandi", "RSA accumulator", "cryptographic accumulator"]
---

### 1-out-of-2 Oblivious Transfer (`OT_1^2`, Rabin 1981; Even–Goldreich–Lempel 1985)

One of the most magical primitives in all of cryptography (**Killean 1988** proved `OT` alone is **complete for ALL multiparty computation**!):
- **Sender (Alice)** holds two secret messages: $(m_0, m_1)$.
- **Receiver (Bob)** holds a secret choice bit: $b \in \{0, 1\}$.
- **After the protocol:**
  - **Bob** learns **$m_b$**—and learns **zero** about $m_{1-b}$!
  - **Alice** learns **zero** about which bit $b$ Bob chose!

### Simple Diffie–Hellman 1-out-of-2 OT (Chou–Orlandi style)
1. **Alice** picks secret $a$, sends $A = g^a$.
2. **Bob** picks secret $k$. Depending on choice bit $b \in \{0, 1\}$, Bob sends:
   - If `b = 0`: $B = g^k$.
   - If `b = 1`: $B = A \cdot g^k$.
3. **Alice** derives **two symmetric keys**:
   - $k_0 = H(B^a)$
   - $k_1 = H((B \cdot A^{-1})^a)$
   Alice encrypts $m_0$ with $k_0$ and $m_1$ with $k_1$, and sends **both ciphertexts**!
4. **Bob** computes $k_b = H(A^k)$ and decrypts **$m_b$**!
   - If `b = 0`: $A^k = g^{ak} = B^a \implies k_0$! (Bob cannot compute $k_1 = H((g^{k-a})^a)$ without solving CDH!)
   - If `b = 1`: $A^k = g^{ak} = (B \cdot A^{-1})^a \implies k_1$! (Bob cannot compute $k_0$!)
   - **Alice** cannot tell whether $B$ is $g^k$ or $A \cdot g^k$ because both look uniformly random!

### Working 1-out-of-2 OT in Python

```python
# For learning only: Chou-Orlandi-style 1-out-of-2 Oblivious Transfer over Z_p*!
import hashlib, secrets

p, q, g = 1019, 509, 4
def derive_key(val):
    return hashlib.sha256(str(val).encode()).digest()

def xor_bytes(a, b):
    return bytes(x ^ y for x, y in zip(a, b))

# Alice has two 16-byte secrets
m0 = b"SECRET_ZERO_1234"
m1 = b"SECRET_ONE__5678"
a = secrets.randbelow(q - 1) + 1
A = pow(g, a, p)

# Bob wants message b = 1
b = 1
k = secrets.randbelow(q - 1) + 1
B = pow(g, k, p) if b == 0 else (A * pow(g, k, p)) % p

# Alice computes BOTH keys & encrypts both (she CANNOT tell what b is!)
k0 = derive_key(pow(B, a, p))
k1 = derive_key(pow((B * pow(A, -1, p)) % p, a, p))
c0 = xor_bytes(m0, k0[:16])
c1 = xor_bytes(m1, k1[:16])

# Bob computes ONLY k_b = H(A^k) and decrypts m_b!
kb = derive_key(pow(A, k, p))
received = xor_bytes(c1 if b == 1 else c0, kb[:16])
print(f"Bob chose b={b}, decrypted: {received.decode()}")
print("Bob's key equals k0?", kb == k0, "| equals k1?", kb == k1)
```

```output
Bob chose b=1, decrypted: SECRET_ONE__5678
Bob's key equals k0? False | equals k1? True
```

### Cryptographic Accumulators (Benaloh & de Mare, 1993)
Think of a **constant-size RSA set summary**: given prime-valued items $\{x_1, \dots, x_n\}$ and base $g \bmod N$ ($N = pq$), compute **$A = g^{\prod x_i} \bmod N$**. Any member $x_j$ proves membership in **one single number** (witness $w_j = g^{\prod_{i \neq j} x_i} \bmod N$) checked by $w_j^{x_j} \stackrel{?}{\equiv} A \pmod N$! *(Used in stateless blockchains and anonymous revocation checks.)*

### Check yourself

<details class="answer">
<summary>In Chou–Orlandi 1-out-of-2 Oblivious Transfer, why can't Bob decrypt the message he did NOT choose?</summary>

Bob only knows $k$ for $B = A^b g^k$. Computing the *other* key would require raising $B \cdot A^{-(1-b)} = A^{\pm 1} g^k$ to Alice's secret $a$, which reduces directly to the **Computational Diffie–Hellman (`CDH`)** problem.
</details>

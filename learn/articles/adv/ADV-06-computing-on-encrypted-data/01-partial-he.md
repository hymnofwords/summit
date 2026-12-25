---
id: ADV-06.01
title: "Ciphertexts you can add or multiply (Partial HE)"
level: L5
hard: false
prereqs: []
cues: ["partial homomorphic encryption", "PHE", "RSA", "ElGamal", "Paillier", "Goldwasser-Micali", "SHE", "FHE"]
---

> [!picture] A jeweler working inside a locked glass glovebox
> You put raw diamonds inside a transparent locked box with thick rubber gloves attached. A jeweler can shape and polish the diamonds **without ever unlocking the box** or walking off with the contents!

### The four tiers of homomorphic encryption

![FHE ciphertext noise growth bar chart approaching the decryption failure ceiling and resetting via bootstrapping](img/overview.svg)

1. **Partial HE (`PHE`):** Unlimited evaluations of **one single** operation (`+` OR `*`):
   - **Textbook RSA:** $E(m_1) \cdot E(m_2) = (m_1 m_2)^e \bmod N = E(m_1 m_2)$ (**multiply only**).
   - **ElGamal:** $(g^{r_1}, m_1 h^{r_1}) \cdot (g^{r_2}, m_2 h^{r_2}) = E(m_1 m_2)$ (**multiply only**); encrypting $g^m$ gives **addition** (limited range!).
   - **Goldwasser–Micali:** $c_1 c_2 \bmod N = E(b_1 \oplus b_2)$ (**XOR only**, 1 bit per ciphertext!).
   - **Paillier:** $E(m_1) \cdot E(m_2) \bmod N^2 = E(m_1 + m_2 \bmod N)$ (**add + scalar multiply**—see [[PUB-07.03]]!).
2. **Somewhat HE (`SHE`):** Both `+` and `*`, for a very small fixed number of operations.
3. **Leveled FHE:** Both `+` and `*` up to a **chosen multiplicative depth $L$** (set modulus $q$ large enough up front—zero bootstrapping needed!).
4. **Fully Homomorphic Encryption (`FHE`):** **Unlimited** `+` and `*` (Turing-complete circuits!) via **bootstrapping**!

### Counting encrypted votes with Paillier (Python)

```python
# For learning only: tallying encrypted YES(1)/NO(0) votes with Paillier!
import math, secrets

p, q = 61, 53
N, N2 = p * q, (p * q) ** 2
lam = math.lcm(p - 1, q - 1)
g, mu = N + 1, pow(lam, -1, N)

def enc(m):
    r = secrets.randbelow(N - 1) + 1
    while math.gcd(r, N) != 1:
        r = secrets.randbelow(N - 1) + 1
    return (pow(g, m, N2) * pow(r, N, N2)) % N2

def dec(c):
    return (((pow(c, lam, N2) - 1) // N) * mu) % N

votes = [1, 0, 1, 1, 0, 1, 1]  # 5 YES, 2 NO
enc_votes = [enc(v) for v in votes]

# Server multiplies ciphertexts WITHOUT ever decrypting any single ballot!
tally_ct = 1
for ct in enc_votes:
    tally_ct = (tally_ct * ct) % N2

print("Server computed encrypted tally:", tally_ct)
print("Trustee decrypted YES count:    ", dec(tally_ct), "(expected 5)")
```

```output
Server computed encrypted tally: ...
Trustee decrypted YES count:     5 (expected 5)
```

*(Warning: in a real election, each voter must also attach a **ZK OR-proof** proving their vote is `0` or `1`—otherwise a cheater submits `Enc(9999)`!)*

### Check yourself

<details class="answer">
<summary>What is the difference between Partial HE, Leveled FHE, and Pure/Fully HE?</summary>

**Partial HE** supports unlimited **addition OR multiplication** (not both). **Leveled FHE** supports both up to a predetermined multiplicative **depth $L$**. **Fully HE** supports **arbitrary unbounded depth** using **bootstrapping** to reset ciphertext noise.
</details>

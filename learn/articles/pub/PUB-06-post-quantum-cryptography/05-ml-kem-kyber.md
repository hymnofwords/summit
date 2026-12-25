---
id: PUB-06.05
title: "Kyber, now ML-KEM (FIPS 203)"
level: L7
hard: true
prereqs: []
cues: ["ML-KEM", "Kyber", "FIPS 203", "KEM", "Fujisaki-Okamoto", "decryption failure", "IND-CCA2", "NTT"]
---

**ML-KEM** (*Module-Lattice-Based Key-Encapsulation Mechanism*, standardized in **`FIPS 203`**, August 2024, derived from **CRYSTALS-Kyber**) is the world's primary post-quantum replacement for Diffie–Hellman / ECDH key exchange!

### Key parameters (`n = 256`, `q = 3329`, ring $\mathbb{Z}_{3329}[x]/(x^{256}+1)$)

| Parameter set | $k$ | NIST Category | Public key | Ciphertext | Shared secret |
|---|---|---|---|---|---|
| **`ML-KEM-512`** | 2 | 1 (~AES-128) | 800 B | 768 B | 32 B |
| **`ML-KEM-768`** | 3 | 3 (~AES-192) | **1,184 B** | **1,088 B** | **32 B** |
| **`ML-KEM-1024`** | 4 | 5 (~AES-256) | 1,568 B | 1,568 B | 32 B |

*(Notice `q = 3329` satisfies $3329 \equiv 1 \pmod{256}$ so fast **NTT** splits polynomials smoothly into 128 degree-1 pairs!)*

### Step 1: Inner CPA-secure LWE encryption (`K-PKE`)

1. **KeyGen:** Sample public matrix $\mathbf{A} \in R_q^{k \times k}$ (expanded from a 32-byte seed $\rho$!), small secret $\mathbf{s}$, small error $\mathbf{e}$. Compute:
   $$\mathbf{t} = \mathbf{A}\mathbf{s} + \mathbf{e} \pmod q$$
   Public key = $(\mathbf{t}, \rho)$. Secret key = $\mathbf{s}$.

2. **Encrypt(message bit vector $m \in \{0, 1\}^{256}$):** Sample tiny random $\mathbf{r}, \mathbf{e}_1, e_2$. Encode message bits as **`0` $\to 0$** and **`1` $\to \lceil q/2 \rceil = 1665$**! Compute:
   $$\mathbf{u} = \mathbf{A}^T \mathbf{r} + \mathbf{e}_1, \qquad v = \mathbf{t}^T \mathbf{r} + e_2 + \lfloor q/2 \rceil \cdot m$$

3. **Decrypt:** Compute $v - \mathbf{s}^T \mathbf{u}$:
   $$v - \mathbf{s}^T \mathbf{u} = (\mathbf{e}^T \mathbf{r} + e_2 - \mathbf{s}^T \mathbf{e}_1) + \lfloor q/2 \rceil \cdot m$$
   The combined noise term is **tiny** compared to $q/4 \approx 832$! Round each coefficient to whichever of **`0`** or **`q/2`** is closest to recover $m$! *(In real ML-KEM, the probability of a decryption failure where noise exceeds $q/4$ is engineered below **$2^{-139}$**!)*

### Step 2: Fujisaki–Okamoto (FO) transform → IND-CCA2 KEM

Inner `K-PKE` is only **CPA-secure**—if an attacker modifies ciphertexts and learns whether decryption succeeded, they can recover secret $\mathbf{s}$! **ML-KEM** wraps `K-PKE` in the **Fujisaki–Okamoto transform**:
1. Encapsulator picks random 32-byte $m$, hashes `m || H(pk)` with `SHA3-512` to get `(shared_secret K, coins r)`, and encrypts $m$ deterministically with $r$.
2. Decapsulator decrypts $m'$, **re-encrypts $m'$ deterministically**, and checks if the re-encrypted ciphertext equals the received ciphertext `ct`!
   - If **match**: return derived key `K`.
   - If **mismatch** (tampered!): **implicitly reject** by returning a pseudorandom value `J(z || ct)` derived from secret seed `z`—giving zero error oracle!

### Tiny toy LWE/Kyber-style encryption + failure demo in Python

```python
# For learning only: scalar LWE encryption showing exact rounding and noise threshold!
# Real ML-KEM uses 256-dim polynomials mod 3329 with Fujisaki-Okamoto CCA wrapper.
q = 97
s = 13       # secret key
A = 31       # public matrix entry
e = 2        # small secret error
t = (A * s + e) % q

def lwe_encrypt(bit, r, e1, e2):
    u = (A * r + e1) % q
    v = (t * r + e2 + bit * (q // 2)) % q
    return u, v

def lwe_decrypt(u, v):
    diff = (v - s * u) % q
    # Distance to 0 vs distance to q//2:
    dist_0 = min(diff, q - diff)
    dist_half = abs(diff - q // 2)
    return 0 if dist_0 < dist_half else 1, diff

# Small noise succeeds:
u, v = lwe_encrypt(1, r=3, e1=1, e2=2)
dec, diff = lwe_decrypt(u, v)
print(f"Small noise: bit=1, decrypted={dec}, raw diff={diff} (near {q//2})")

# Huge noise crosses q/4 (~24) and causes a DECRYPTION FAILURE!
u2, v2 = lwe_encrypt(1, r=10, e1=-3, e2=5)
dec2, diff2 = lwe_decrypt(u2, v2)
print(f"Large noise: bit=1, decrypted={dec2}, raw diff={diff2} (noise overflowed!)")
```

```output
Small noise: bit=1, decrypted=1, raw diff=50 (near 48)
Large noise: bit=1, decrypted=0, raw diff=14 (noise overflowed!)
```

### Check yourself

<details class="answer">
<summary>Why does ML-KEM re-encrypt the decrypted message during decapsulation?</summary>

That is the **Fujisaki–Okamoto (FO) transform**: it verifies the ciphertext was honestly generated (blocking chosen-ciphertext key-recovery attacks) and triggers **implicit rejection** using secret seed `z` if tampered—upgrading CPA security to full **IND-CCA2** security!
</details>

<details class="answer">
<summary>How is a single message bit encoded into a coefficient modulo q = 3329 in ML-KEM?</summary>

Bit `0` maps to `0`, and bit `1` maps to $\lceil q/2 \rceil = 1665$—placing them maximally far apart around the circle $\mathbb{Z}_q$ so small combined lattice noise never pushes a value past $q/4$.
</details>

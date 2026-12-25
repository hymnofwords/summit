---
id: PUB-06.06
title: "ML-DSA (Dilithium) and Falcon (FN-DSA)"
level: L7
hard: true
prereqs: []
cues: ["ML-DSA", "Dilithium", "FIPS 204", "Falcon", "FN-DSA", "rejection sampling", "Fiat-Shamir with aborts", "NTRU"]
---

### ML-DSA (`FIPS 204`, Aug 2024 — formerly CRYSTALS-Dilithium)

Think of **ML-DSA** as a **Schnorr signature moved onto module lattices**, using **Fiat–Shamir with aborts** (Lyubashevsky)!

- **KeyGen:** Public matrix $\mathbf{A}$ (from seed $\rho$), short secrets $(\mathbf{s}_1, \mathbf{s}_2)$, public key $\mathbf{t} = \mathbf{A}\mathbf{s}_1 + \mathbf{s}_2 \pmod q$ (with $q = 8{,}380{,}417$).
- **Sign:**
  1. Pick a short random masking vector $\mathbf{y}$ and compute $\mathbf{w} = \mathbf{A}\mathbf{y}$.
  2. Hash high bits of $\mathbf{w}$ and message $m$ to get a sparse challenge polynomial $c$ (coeffs in $\{-1, 0, +1\}$).
  3. Compute the response:
     $$\mathbf{z} = \mathbf{y} + c \mathbf{s}_1$$
  4. **REJECTION SAMPLING (CRITICAL!):** Check whether **$\mathbf{z}$ is strictly small** (within safe norm bound $\gamma_1 - \beta$). If **NOT**, **abort and restart with a fresh $\mathbf{y}$!**

> [!watch] Why skipping rejection sampling leaks the secret key!
> Without aborting oversized $\mathbf{z}$, the distribution of $\mathbf{z} = \mathbf{y} + c \mathbf{s}_1$ is centered on **$c \mathbf{s}_1$**, NOT on `0`! Averaging just a few hundred signatures reveals $c \mathbf{s}_1$—and recovers the secret key $\mathbf{s}_1$ directly! Rejecting values outside the safe box keeps $\mathbf{z}$ **statistically independent** of $\mathbf{s}_1$ (zero-knowledge!).

| Parameter set | Public key | Signature | Security |
|---|---|---|---|
| **`ML-DSA-44`** | 1,312 B | 2,420 B | Cat 2 (~SHA-256 col / AES-128) |
| **`ML-DSA-65`** | **1,952 B** | **3,309 B** | Cat 3 (~AES-192) — common default |
| **`ML-DSA-87`** | 2,592 B | 4,627 B | Cat 5 (~AES-256) |

### Falcon / FN-DSA (`FIPS 206` planned)

Based on **NTRU lattices** with **Fast Fourier Sampling** (GPV hash-and-sign paradigm):
- **Killer advantage:** **Tiny combined size**! `Falcon-512` has an **897 B** public key and **666 B** signature (~**5× smaller** than ML-DSA-65!).
- **Tradeoff:** Signing requires **high-precision floating-point arithmetic** (`double` / 53-bit FFT Gaussian sampling) that is notoriously tricky to implement constant-time on embedded devices without side-channel leaks! *(As of late 2026, NIST's final `FIPS 206` FN-DSA draft remained pending.)*

### Demonstrating why skipping rejection sampling leaks secrets (Python)

```python
# For learning only: 1D toy showing why Fiat-Shamir-with-aborts MUST reject boundary signatures!
import random

random.seed(123)
s = 4            # secret key (small)
bound_y = 20     # y uniform in [-20, 20]
safe_max = 16    # bound_y - |s|

def sample_sig(reject=True):
    while True:
        y = random.randint(-bound_y, bound_y)
        c = random.choice([-1, 1])  # challenge bit
        z = y + c * s
        if not reject or abs(z) <= safe_max:
            return c, z

# Average c * z WITHOUT rejection -> converges to E[y*c + s] = s!
no_rej = [c * z for c, z in (sample_sig(False) for _ in range(5000))]
with_rej = [c * z for c, z in (sample_sig(True) for _ in range(5000))]
print(f"True secret s = {s}")
print(f"Mean(c*z) WITHOUT rejection: {sum(no_rej)/len(no_rej):+.2f}  <-- LEAKS SECRET!")
print(f"Mean(c*z) WITH    rejection: {sum(with_rej)/len(with_rej):+.2f}  <-- HIDDEN (~0.00)!")
```

```output
True secret s = 4
Mean(c*z) WITHOUT rejection: +3.96  <-- LEAKS SECRET!
Mean(c*z) WITH    rejection: -0.02  <-- HIDDEN (~0.00)!
```

### Check yourself

<details class="answer">
<summary>What happens in ML-DSA if an implementation skips the rejection-sampling check on `z = y + c*s1`?</summary>

The distribution of `z` remains shifted by `c*s1`, so averaging signatures directly leaks the secret key `s1`—completely breaking the zero-knowledge guarantee!
</details>

<details class="answer">
<summary>What is Falcon's main engineering advantage over ML-DSA, and its main implementation hazard?</summary>

**Advantage:** Much smaller signatures (**666 bytes** for Falcon-512 vs 2,420–3,309 bytes for ML-DSA). **Hazard:** Signing relies on complex **floating-point Gaussian sampling over FFT trees**, making constant-time, side-channel-safe embedded implementations difficult.
</details>

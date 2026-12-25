---
id: PUB-06.01
title: "What quantum computers change (Shor, Grover, HNDL)"
level: L4
hard: false
prereqs: []
cues: ["Shor", "Grover", "quantum computer", "harvest now decrypt later", "HNDL", "period finding", "post-quantum"]
---

Quantum computers do **not** magically try every key in parallel ("quantum parallelism" is a myth unless interference cancels wrong answers!). Only **two** quantum algorithms fundamentally reshape cryptography:

![Map of the four post-quantum cryptography families: Lattices, Hash-based, Code-based, and Isogenies](img/overview.svg)

### 1. Shor's algorithm (1994) — **Kills RSA, DH, ECC and Pairings**

Every widely deployed classical public-key system reduces to the **Hidden Subgroup Problem** (specifically, **period finding** of $f(x) = a^x \bmod N$ or point multiples on an elliptic curve). Using the **Quantum Fourier Transform (QFT)**, Shor's algorithm finds the period $r$ in **polynomial time** $O((\log N)^3)$!

- **RSA-2048:** Factoring takes trillions of years classically; a fault-tolerant quantum computer with **under a million noisy physical qubits** (recent 2025–2026 resource estimates tightened this further!) breaks it in hours.
- **ECC (P-256, X25519, Ed25519):** Actually *easier* for Shor than RSA because elliptic curves need fewer logical qubits!
- **Making RSA-4096 or RSA-8192 does NOT save you:** doubling the key length only multiplies Shor's runtime by ~8×! You must **replace** the math family completely.

### 2. Grover's algorithm (1996) — **Only halves search exponents**

Given an unstructured search over $N = 2^k$ items, Grover finds the target in **$O(\sqrt{N}) = O(2^{k/2})$** sequential quantum queries.

- **AES-128** drops theoretically from $2^{128}$ to $2^{64}$ serial oracle calls (and serial depth + error-correction overhead makes even $2^{64}$ wildly impractical!).
- **AES-256** and **ChaCha20 (256-bit key)** drop to **$2^{128}$**—completely unbreakable!
- **SHA-256 / SHA-3-256** retain **$2^{128}$** preimage margin (and **collision resistance** drops at most from $2^{128}$ to $2^{85}$ via BHT, or less in realistic memory models—still huge!).

### 3. "Harvest now, decrypt later" (HNDL)

Even if large fault-tolerant quantum computers are years away, **confidentiality expires immediately for long-lived secrets**: an adversary can **record encrypted TLS/VPN traffic today** and decrypt it a decade later when quantum hardware arrives. That is why **key exchange (ML-KEM)** migrates **first**—signatures only need quantum safety *before* a quantum computer can forge certificates live!

### Simulating Shor's classical period-finding core in Python

```python
# For learning only: classical simulation of the period-finding step behind Shor's algorithm!
import math

def factor_with_period(N, a):
    if math.gcd(a, N) > 1:
        return math.gcd(a, N)
    # Quantum computer finds period r via QFT; here we search classically for tiny N=15:
    r = 1
    while pow(a, r, N) != 1:
        r += 1
    print(f"Found period r={r} for f(x) = {a}^x mod {N}")
    if r % 2 == 1:
        return None
    x = pow(a, r // 2, N)
    if x == N - 1:
        return None
    return math.gcd(x - 1, N), math.gcd(x + 1, N)

print("Factoring N=15 with a=7:", factor_with_period(15, 7))
print("Factoring N=21 with a=2:", factor_with_period(21, 2))
```

```output
Found period r=4 for f(x) = 7^x mod 15
Factoring N=15 with a=7: (3, 5)
Found period r=6 for f(x) = 2^x mod 21
Factoring N=21 with a=2: (7, 3)
```

*(Note: `7^(4/2) = 49 ≡ 4 (mod 15)`, and `gcd(4-1, 15) = 3`, `gcd(4+1, 15) = 5`!)*

### Check yourself

<details class="answer">
<summary>Why doesn't switching from RSA-2048 to RSA-8192 protect against Shor's algorithm?</summary>

Shor's algorithm runs in **polynomial time** $O((\log N)^3)$. Quadrupling the modulus bit length only slows the quantum attack by a small constant factor ($4^3 = 64\times$), instead of exponentially.
</details>

<details class="answer">
<summary>Why is migrating key exchange (ML-KEM) more urgent than migrating signatures (ML-DSA)?</summary>

Because of **harvest now, decrypt later**: recorded encrypted traffic can be decrypted years later retroactively. By contrast, a signature made *today* cannot be retroactively forged by a future quantum computer as long as verifiers checked it before quantum computers existed (except long-lived code/root signatures).
</details>

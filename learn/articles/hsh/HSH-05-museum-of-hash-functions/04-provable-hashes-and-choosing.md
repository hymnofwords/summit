---
id: HSH-05.04
title: "Provable hashes from public-key math and choosing today"
level: L5
hard: false
prereqs: []
cues: ["discrete-log hash", "Chaum-van Heijst-Pfitzmann", "provable hash", "choosing a hash", "SHA-256", "SHA-3", "BLAKE3"]
---

Can a hash function's collision resistance be **proven** equivalent to a classic hard math problem like the discrete logarithm?

### The Chaum–van Heijst–Pfitzmann hash (1991)

Pick a large safe prime $p = 2q + 1$ and two generators $g, h$ of the prime-order-$q$ subgroup (where nobody knows $\log_g h$). Hash a pair $(x_1, x_2) \in \mathbb{Z}_q^2$ as:

$$H(x_1, x_2) = g^{x_1} h^{x_2} \bmod p$$

**Proof of collision resistance:** If you ever find a collision $(x_1, x_2) \neq (x_1', x_2')$ with $H(x_1, x_2) = H(x_1', x_2')$:

$$g^{x_1 - x_1'} \equiv h^{x_2' - x_2} \pmod p \implies \log_g h \equiv (x_1 - x_1')(x_2' - x_2)^{-1} \pmod q$$

You literally **solved the discrete logarithm problem**! *(Notice this exact formula is also a **Pedersen commitment**—see [[ADV-01.01]]!)*

### Toy demo: finding a collision reveals the secret discrete log

```python
# For learning only: proves a collision in g^x1 * h^x2 mod p immediately exposes log_g(h)!
p, q = 107, 53  # p = 2q + 1 safe prime
g = 4           # order-53 generator (2^2 mod 107)
secret_d = 19   # unknown to hash users
h = pow(g, secret_d, p)

def dlog_hash(x1, x2):
    return (pow(g, x1, p) * pow(h, x2, p)) % p

# Search tiny table for a collision
seen = {}
for x1 in range(q):
    for x2 in range(q):
        val = dlog_hash(x1, x2)
        if val in seen and seen[val] != (x1, x2):
            x1p, x2p = seen[val]
            recovered = ((x1 - x1p) * pow((x2p - x2) % q, -1, q)) % q
            print(f"Collision: ({x1},{x2}) and ({x1p},{x2p}) -> hash {val}")
            print(f"True secret log_g(h) = {secret_d}, Recovered = {recovered}")
            raise SystemExit
        seen[val] = (x1, x2)
```

```output
Collision: (0,1) and (19,0) -> hash 37
True secret log_g(h) = 19, Recovered = 19
```

*(Why aren't these used as general hashes? They are **10,000× slower** than SHA-256, require huge trusted parameters, and fall to quantum computers running Shor's algorithm!)*

### Decision guide for hashing in 2026

- **General standards / interoperability / signatures / Merkle trees:** **`SHA-256`** (or `SHA-512` on 64-bit servers). Always wrap in **`HMAC`** when keying!
- **Need resistance to length extension + modern standard:** **`SHA3-256`**, **`SHAKE256`**, or **`SHA-512/256`**.
- **Maximum software throughput (files, deduplication, content addressing, KDFs):** **`BLAKE3`** or **`BLAKE2b`**.
- **Passwords (slow, memory-hard!):** **`Argon2id`** (fallback: `scrypt`, `bcrypt`)—**never** plain SHA-256/SHA-3/BLAKE3!
- **Zero-knowledge circuits (arithmetic-friendly):** **`Poseidon2`** or **`Rescue`** (inside ZK SNARK/STARK circuits only—not general replacement).

### Check yourself

<details class="answer">
<summary>What happens if someone discovers a collision in the Chaum–van Heijst–Pfitzmann hash $g^{x_1} h^{x_2} \bmod p$?</summary>

They can immediately compute the secret discrete logarithm $\log_g h = (x_1 - x_1')(x_2' - x_2)^{-1} \bmod q$ in a single modular division!
</details>

<details class="answer">
<summary>Why should you never hash user passwords directly with BLAKE3 even though BLAKE3 is ultra-secure?</summary>

BLAKE3 is designed to be **as fast as possible** (gigabytes per second per core), which lets an attacker test billions of password guesses per second on a GPU. Passwords require a **memory-hard, deliberately slow** KDF like **`Argon2id`**.
</details>

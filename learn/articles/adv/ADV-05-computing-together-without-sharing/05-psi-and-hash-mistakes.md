---
id: ADV-05.05
title: "Private Set Intersection (PSI) and hash-only mistakes"
level: L6
hard: false
prereqs: []
cues: ["PSI", "Private Set Intersection", "OPRF", "contact discovery", "phone number hash", "dictionary attack"]
---

### Why naive "hash both lists and compare" is BROKEN!

Suppose a chat app wants to find which of your contacts also use the app—so it uploads `SHA-256(phone_number)`! **Catastrophic privacy failure!** There are only roughly **$10^{10}$ valid phone numbers worldwide**—a modern GPU hashes **all of them in minutes**, instantly reversing every single `SHA-256` hash!

### DH-Based Private Set Intersection (`PSI`)

Using a prime-order-$q$ group (like `ristretto255`), Alice holds set $A$, Bob holds set $B$:
1. **Alice** hashes each item to the curve and blinds with secret $a$: sends **`H(x)^a`** for all $x \in A$ (shuffled!).
2. **Bob** blinds Alice's list with his secret $b$ (sends **`H(x)^{ab}`** back to Alice!), AND sends his own blinded list **`H(y)^b`** for all $y \in B$.
3. **Alice** applies her secret $a$ to Bob's list to get **`H(y)^{ab}`**, and simply checks which entries **match**!
   - **Matching items:** $x = y \implies H(x)^{ab} = H(y)^{ab}$!
   - **Non-matching items:** Completely unlinkable random curve points (DDH!), **zero brute-force dictionary attack** because Bob never releases $b$!

*(Production `OPRF`-based PSI upgrades this further using fast OT-extension oblivious PRFs for millions of records in seconds—used in **Apple/Google password breach checks**, **Private Ad Attribution**, and **Signal contact discovery**!)*

### Quantifying why unsalted AND salted hashes fail contact discovery

Suppose a service checks 10-digit North American phone numbers (`~10^10` possible values; even globally, `< 10^12` active mobile numbers). A single modern consumer GPU computes over **$10^{10}$ SHA-256 hashes per second**:

| Naive scheme | Entropy of phone number | GPU time to enumerate ALL numbers | Safe? |
|---|---|---|---|
| `SHA-256(phone)` | ~33 bits | **~1 second** | **Broken** |
| Truncated 64-bit hash | ~33 bits input | **~1 second** (still enumerable!) | **Broken** |
| Shared static salt `HMAC(K_app, phone)` | ~33 bits if app binary leaks `K_app` | **~1 second** after reversing app | **Broken** |
| **DH-PSI / OPRF-PSI** | Protected by server secret $b$ | **Impossible offline** (rate-limited online!) | **Strong** |

### Two subtle operational pitfalls in real PSI deployments

1. **Forgetting to shuffle (`permutation leak`):** In DH-PSI, if Alice receives `H(x)^{ab}` in the **same order** as Bob's original list `H(y)^b`, Alice learns Bob's row order (or metadata positions). Both parties must shuffle their transmitted lists randomly!
2. **Repeated online probing / query-size leakage:** If Alice is allowed to query a 1-item set containing a single guessed phone number 10 million times, she brute-forces the database *online* regardless of how strong the cryptography is! Production systems add **strict rate limiting**, **size padding**, or **k-anonymity hash prefixes** (e.g., Have I Been Pwned / Chrome password check sends a short prefix bucket so the server returns all matches inside that bucket!).

### Working DH-PSI in Python

```python
# For learning only: tiny DH-based Private Set Intersection!
import hashlib, secrets

p, q, g = 1019, 509, 4
def hash_to_group(item: str) -> int:
    h = int.from_bytes(hashlib.sha256(item.encode()).digest(), "big") % q
    return pow(g, h or 1, p)

alice_set = ["alice@ex.com", "carol@ex.com", "dave@ex.com"]
bob_set   = ["bob@ex.com", "carol@ex.com", "eve@ex.com"]

a = secrets.randbelow(q - 1) + 1
b = secrets.randbelow(q - 1) + 1

# Step 1: Alice sends H(x)^a; Bob raises them to b -> H(x)^(ab)
alice_a = [pow(hash_to_group(x), a, p) for x in alice_set]
alice_ab = [pow(v, b, p) for v in alice_a]

# Step 2: Bob sends H(y)^b; Alice raises them to a -> H(y)^(ab)
bob_b = [pow(hash_to_group(y), b, p) for y in bob_set]
bob_ab = {pow(v, a, p) for v in bob_b}

intersection = [x for x, v in zip(alice_set, alice_ab) if v in bob_ab]
print("Shared items found privately:", intersection)
```

```output
Shared items found privately: ['carol@ex.com']
```

### Check yourself

<details class="answer">
<summary>Why is uploading unsalted SHA-256 hashes of phone numbers unsafe for private contact discovery?</summary>

Phone numbers come from a **tiny low-entropy domain** ($\sim 10^{10}$ values). An attacker easily builds a lookup table hashing every possible number on a GPU to recover every plaintext phone number immediately.
</details>

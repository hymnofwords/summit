---
id: PUB-08.03
title: "Ring signatures (LSAG/Monero), group, proxy and fail-stop signatures"
level: L6
hard: false
prereqs: []
cues: ["ring signature", "LSAG", "Monero", "key image", "group signature", "proxy signature", "fail-stop signature"]
---

### Ring signatures (Rivest, Shamir, Tauman, 2001)

A **ring signature** lets you spontaneously gather **any list of public keys** $\{pk_1, \dots, pk_n\}$ (say, every board member's public key—**without their permission or coordination!**) and produce a single signature proving:

> *"One of the $n$ private keys in this ring signed $m$—and no mathematical power on Earth can tell which one!"*

**How a ring closes (intuition):**
Chain $n$ Schnorr-like hash challenges in a **circle** (`c_0 -> c_1 -> ... -> c_{n-1} -> c_0`). For every decoy member $j \neq s$, pick a **random response $r_j$** first and compute the next challenge $c_{j+1} = H(m, \text{ring}, \dots)$. When you arrive back at your own slot $s$, **you know the secret key $x_s$**, so you solve $r_s = k - c_s x_s \bmod q$ to **close the loop seamlessly**!

### Linkable Ring Signatures (`LSAG` — Used in Monero!)

Plain ring signatures hide who signed—meaning in a cryptocurrency, someone could **spend the same coin twice** anonymously! **LSAG** (*Linkable Spontaneous Anonymous Group*) adds a deterministic **key image (link tag)**:

$$I = x_s \cdot H_p(pk_s)$$

and proves in zero knowledge that $\log_G(pk_s) = \log_{H_p(pk_s)}(I)$!
- **Nobody** learns which ring member $s$ produced $I$ (DDH keeps $I$ unlinkable to $pk_s$).
- **If the same key signs TWICE**, the **exact same tag $I$** pops out—instantly rejecting double-spends! *(Monero upgrades this further to `CLSAG` + `RingCT` amounts.)*

### Group, Proxy and Fail-Stop signatures

| Scheme | Core superpower | Key manager? | Use case |
|---|---|---|---|
| **Ring / LSAG** | Spontaneous "1 of $n$" anonymity; un-revocable | **None** | **Monero**, anonymous leaks |
| **Group signature** (Chaum–van Heyst, 1991) | Sign as unnamed member; **Group Manager** can *open* identity! | **Yes** | Enterprise badges, **TPM/Intel EPID** attestation |
| **Proxy signature** | Alice delegates narrow signing rights to Bob | No (Alice only) | Temporary vacation/delegate keys |
| **Fail-stop signature** | If a supercomputer breaks your key and forges a sig, **you can prove the forgery mathematically!** | No | Theoretical defense against total key-break |

### Toy Schnorr ring signature (3 members) in Python

```python
# For learning only: tiny 3-member Schnorr ring signature over Z_p*!
import hashlib, secrets

p, q, g = 1019, 509, 4  # p = 2q + 1, g has prime order q = 509
def H_q(*parts):
    h = hashlib.sha256("|".join(map(str, parts)).encode()).digest()
    return int.from_bytes(h, "big") % q

# 3 members: signer is index 1
sk = [secrets.randbelow(q - 1) + 1 for _ in range(3)]
pk = [pow(g, x, p) for x in sk]
s_idx = 1
msg = "whistleblow-report-2026"

def ring_sign(msg, pk, s_idx, x_s):
    n = len(pk)
    c = [0] * n
    r = [0] * n
    alpha = secrets.randbelow(q - 1) + 1
    c[(s_idx + 1) % n] = H_q(msg, pk, pow(g, alpha, p))
    for offset in range(1, n):
        i = (s_idx + offset) % n
        r[i] = secrets.randbelow(q)
        L = (pow(g, r[i], p) * pow(pk[i], c[i], p)) % p
        c[(i + 1) % n] = H_q(msg, pk, L)
    # Close the ring using secret key x_s!
    r[s_idx] = (alpha - c[s_idx] * x_s) % q
    return c[0], r

def ring_verify(msg, pk, c0, r):
    c = c0
    for i in range(len(pk)):
        L = (pow(g, r[i], p) * pow(pk[i], c, p)) % p
        c = H_q(msg, pk, L)
    return c == c0

c0, r = ring_sign(msg, pk, s_idx, sk[s_idx])
print("Ring signature valid?    ", ring_verify(msg, pk, c0, r))
print("Tampered message valid?  ", ring_verify("fake", pk, c0, r))
```

```output
Ring signature valid?     True
Tampered message valid?   False
```

### Check yourself

<details class="answer">
<summary>What is the crucial difference between a ring signature and a group signature?</summary>

A **ring signature** needs **zero setup and no manager**—anyone can grab public keys off the internet and nobody can revoke anonymity. A **group signature** requires a **Group Manager** who issues member credentials and holds a secret trapdoor capable of unmasking the signer in a dispute.
</details>

<details class="answer">
<summary>How does Monero prevent someone from spending the same coin twice using a ring signature?</summary>

With a **Linkable Ring Signature (`LSAG`/`CLSAG`)**: every signature includes a deterministic **key image** $I = x_s \cdot H_p(pk_s)$. Observers can't link $I$ to $pk_s$, yet signing twice with the same private key emits the exact same $I$ and is rejected!
</details>

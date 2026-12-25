---
id: PUB-06.02
title: "One-time hash signatures: Lamport and Winternitz (WOTS+)"
level: L4
hard: false
prereqs: []
cues: ["Lamport", "Winternitz", "WOTS", "WOTS+", "one-time signature", "hash-based signature", "checksum"]
---

Hash-based signatures make the **fewest mathematical assumptions** in all of cryptography: if `SHA-256` or `SHAKE256` is secure, these signatures resist **every** classical and quantum attack!

### Lamport One-Time Signature (1979)

To sign a **single 256-bit message digest** $h = H(m)$:
- **Private key:** 256 **pairs** of random 32-byte secrets: $(sk_{i,0}, sk_{i,1})$ for $i = 0 \dots 255$ (16 KB total).
- **Public key:** Hash every secret: $(pk_{i,0}, pk_{i,1}) = (H(sk_{i,0}), H(sk_{i,1}))$ (16 KB total).
- **Sign:** For each bit $b_i \in \{0, 1\}$ of $h$, reveal **$sk_{i, b_i}$** (256 secrets = **8 KB signature**!).
- **Verify:** Hash each revealed value and confirm it equals $pk_{i, b_i}$!

> [!watch] Never sign twice with a one-time key!
> Signing two different messages exposes **both** $sk_{i,0}$ and $sk_{i,1}$ wherever their digests differ! An attacker can immediately forge signatures on **any** message whose bits match the exposed secrets!

### Winternitz One-Time Signature (WOTS / WOTS+)

Lamport signatures are huge (8 KB). **Winternitz** trades CPU hashing for smaller signatures by hashing in **chains** of length $w - 1$ (typically $w = 16$, so 4 bits = 1 hex digit per chain!):
- Start from random secret $sk_i$, hash it $w - 1 = 15$ times to get $pk_i = H^{15}(sk_i)$.
- To sign hex digit $d \in \{0, \dots, 15\}$, reveal $H^d(sk_i)$. Verifier finishes the remaining $15 - d$ hashes to check $pk_i$!
- **Crucial checksum trick!** Without a checksum, an attacker who sees $H^d(sk_i)$ could hash *forward* to forge any **larger** digit $d' > d$! So WOTS appends a **complementary checksum** $C = \sum (15 - d_i)$: increasing any digit *decreases* the checksum, forcing the attacker to **invert** a hash on some checksum chain—impossible!

### Toy Lamport sign + break-on-reuse demo in Python

```python
# For learning only: Lamport OTS over a 16-bit hash digest (shows why reuse breaks it!).
import hashlib, secrets

def H(b: bytes) -> bytes:
    return hashlib.sha256(b).digest()[:8]

def lamport_keygen():
    sk = [(secrets.token_bytes(8), secrets.token_bytes(8)) for _ in range(16)]
    pk = [(H(a), H(b)) for a, b in sk]
    return sk, pk

def digest16(msg: bytes) -> list[int]:
    d = hashlib.sha256(msg).digest()[:2]
    val = int.from_bytes(d, "big")
    return [(val >> (15 - i)) & 1 for i in range(16)]

def lamport_sign(sk, msg):
    bits = digest16(msg)
    return [sk[i][bits[i]] for i in range(16)]

def lamport_verify(pk, msg, sig):
    bits = digest16(msg)
    return all(H(sig[i]) == pk[i][bits[i]] for i in range(16))

sk, pk = lamport_keygen()
m1, m2 = b"pay alice 10", b"pay bob 20"
s1 = lamport_sign(sk, m1)
s2 = lamport_sign(sk, m2)
print("Valid sig 1:", lamport_verify(pk, m1, s1))
print("Valid sig 2:", lamport_verify(pk, m2, s2))

# Check how many bit positions leaked BOTH secrets after signing twice:
both = sum(1 for b1, b2 in zip(digest16(m1), digest16(m2)) if b1 != b2)
print(f"Signing twice exposed BOTH secrets at {both}/16 bit positions!")
```

```output
Valid sig 1: True
Valid sig 2: True
Signing twice exposed BOTH secrets at 9/16 bit positions!
```

### Check yourself

<details class="answer">
<summary>Why does Winternitz OTS (WOTS) require a checksum appended to the message digits?</summary>

Because hash chains move freely **forward**: given $H^d(sk_i)$, anyone can compute $H^{d'}(sk_i)$ for any $d' > d$. Adding $C = \sum (w - 1 - d_i)$ ensures that raising any message digit forces lowering at least one checksum digit, which would require inverting the cryptographic hash.
</details>

<details class="answer">
<summary>What happens if a Lamport private key signs two different messages?</summary>

Every bit position where the two message digests differ reveals **both** private secrets `(sk[i][0], sk[i][1])`. An attacker combines exposed halves to forge signatures on exponentially many new messages!
</details>

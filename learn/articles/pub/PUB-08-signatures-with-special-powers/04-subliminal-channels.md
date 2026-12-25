---
id: PUB-08.04
title: "Subliminal channels in signatures (Simmons' prisoners)"
level: L6
hard: true
prereqs: []
cues: ["subliminal channel", "Gustavus Simmons", "prisoners problem", "DSA nonce", "RFC 6979", "kleptography"]
---

In **1984**, Gustavus Simmons asked a startling question: suppose Alice and Bob are in jail, and **Warden Wendy** inspects every **digitally signed** letter they pass to each other. Can Alice **smuggle a hidden secret message** to Bob *inside* a completely valid signature without Wendy noticing?

### Yes—through the random nonce $k$!

In **DSA / ECDSA** (and randomized ElGamal signatures), the signer picks a fresh secret nonce $k$ for each signature:

$$r = (g^k \bmod p) \bmod q, \qquad s = k^{-1}(H(m) + x \cdot r) \bmod q$$

If Alice and Bob secretly share Alice's signing key $x$ (broadband channel!), Alice simply **replaces the random nonce $k$ with her secret message $M_{\text{secret}}$**!
- To **Wendy**, $(r, s)$ looks 100% statistically uniform and valid!
- To **Bob** (who knows $x$), he simply rearranges the signature equation to read $M_{\text{secret}}$ straight out:
  $$k = s^{-1}(H(m) + x \cdot r) \bmod q!$$

Even worse (**narrowband** channels): even **without** knowing $x$, an attacker who controls Alice's HSM/signing library can bias the nonce $k$ until a chosen bit of $r$ equals the next secret key bit—silently exfiltrating the entire private key out through valid TLS or Bitcoin signatures (**kleptography**, Young & Yung)!

### How to slam subliminal channels shut

- **Deterministic nonces (`RFC 6979` / `Ed25519`):** Derive $k = \text{HMAC}(sk, H(m))$ deterministically so a signer has no free randomness choice (though an attacker still tries grinding message formatting).
- **Warden-randomized / unique signatures:** Signatures that are **mathematically unique** per `(sk, m)` (like full-domain-hash RSA or **BLS**!) leave **zero bits of freedom** for a signer to hide anything!

### Working Python demo: smuggling a secret inside a DSA signature

Notice how **completely indistinguishable** the smuggled signature looks to Warden Wendy—standard DSA verification passes with `True`, yet Bob pulls Alice's secret message straight out of the nonce `k`!

```python
# For learning only: demonstrates Simmons' broadband subliminal channel in DSA.
import hashlib

p, q, g = 1019, 509, 4
x = 137  # shared secretly between Alice and Bob
y = pow(g, x, p)

cover_msg = b"Nothing suspicious here, Wendy."
h = int.from_bytes(hashlib.sha256(cover_msg).digest(), "big") % q

# Alice embeds secret integer M=42 directly as the DSA nonce k!
secret_msg = 42
k = secret_msg
r = pow(g, k, p) % q
s = (pow(k, -1, q) * (h + x * r)) % q

# Warden Wendy verifies signature -> looks 100% valid!
w = pow(s, -1, q)
v = ((pow(g, (h * w) % q, p) * pow(y, (r * w) % q, p)) % p) % q
print("Wendy checks signature valid?   ", v == r)

# Bob (holding x) extracts secret message straight from (r, s):
recovered = (pow(s, -1, q) * (h + x * r)) % q
print("Bob extracts subliminal message:", recovered)
```

```output
Wendy checks signature valid?    True
Bob extracts subliminal message: 42
```

### Broadband vs narrowband vs kleptographic channels

| Channel type | Receiver needs signing key $x$? | Capacity per signature | Real-world threat |
|---|---|---|---|
| **Broadband** (Simmons 1984) | **Yes** | Full nonce size (~256 bits) | Covert exfiltration between insiders |
| **Narrowband** (Simmons) | **No** (public info only!) | ~1–16 bits (by grinding $k$) | Slow leak past strict HSM auditor |
| **Kleptography / SETUP** (Young & Yung) | Backdoor key $pk_{\text{att}}$ | Steals $x$ over **2 signatures**! | Trojaned hardware wallet / RNG (`Dual_EC` cousin!) |

**Defending against compromised signers (`RFC 6979` isn't enough alone!):** Deterministic nonces (`RFC 6979`) stop an *accidental* weak RNG—yet a *malicious* HSM can still grind a fake nonce ignoring `RFC 6979`! High-assurance systems therefore use **verifiable random nonces**, **unique deterministic signatures (`BLS`, `RSA-FDH`)**, or **multiparty threshold signing** where no single device picks $k$ alone!

### Check yourself

<details class="answer">
<summary>Where do randomized signatures like ECDSA hide a broadband subliminal channel?</summary>

Inside the per-signature random nonce $k$. A receiver sharing the signing key $x$ recovers $k = s^{-1}(H(m) + x r) \bmod q$, while outside observers see only a statistically uniform valid signature.
</details>

<details class="answer">
<summary>Why do BLS signatures eliminate subliminal channels completely?</summary>

BLS signatures are **unique and deterministic**—for any given `(sk, message)`, there is only **one** valid signature point in the group, leaving zero entropy or grinding freedom to smuggle hidden data.
</details>

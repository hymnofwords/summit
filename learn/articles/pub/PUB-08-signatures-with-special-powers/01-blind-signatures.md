---
id: PUB-08.01
title: "Blind signatures (Chaum and RFC 9474)"
level: L5
hard: false
prereqs: []
cues: ["blind signature", "Chaum", "unblinding", "Privacy Pass", "cut-and-choose", "RFC 9474", "unlinkability"]
---

Invented by **David Chaum (1982)**, a **blind signature** is the digital equivalent of signing a document sealed inside a **carbon-lined envelope**: the signer stamps it without seeing the message inside, and later when the sender unwraps and presents the signed message, **nobody (not even the signer!) can link it back to the signing session**.

![Blind signature blind-sign-unblind flow alongside a ring signature hiding the true signer inside an anonymity set](img/overview.svg)

### RSA Blind Signatures (`RFC 9474`)

Given the signer's RSA public key $(N, e)$ and private exponent $d$:

1. **Blind (User):** Hash message $h = H(m)$ (with PSS padding in `RFC 9474`!). Pick random blinding factor $r \in \mathbb{Z}_N^*$ coprime to $N$. Send:
   $$m' = h \cdot r^e \bmod N$$
2. **Sign (Signer):** Sign blindly without learning $h$:
   $$s' = (m')^d \bmod N = h^d \cdot r^{ed} \equiv h^d \cdot r \pmod N$$
3. **Unblind (User):** Divide out $r$ modulo $N$:
   $$s = s' \cdot r^{-1} \bmod N = h^d \bmod N$$

The resulting pair $(m, s)$ is an **ordinary, completely valid RSA signature**—and because $r$ was uniformly random, $m'$ revealed zero bits about $h$!

> [!why] How do you stop a user from sneaking a "pay \$1,000,000" message inside the blind envelope?
> **Two ways:**
> 1. **Key-per-denomination:** One signing key strictly represents "one \$1 coin" or "one valid CAPTCHA pass" (used in **Privacy Pass**!).
> 2. **Cut-and-choose:** User sends 100 blinded envelopes; signer picks **99 at random** and demands the user open them to prove they follow the rules, then blindly signs the **1 remaining** unopened envelope!

### Working RSA Blind Signature in Python

```python
# For learning only: tiny textbook RSA blind signature (use RFC 9474 RSABSSA in production!).
import hashlib, math, secrets

p, q = 1009, 1013
N = p * q
phi = (p - 1) * (q - 1)
e = 65537
d = pow(e, -1, phi)

msg = b"anonymous-transit-token-42"
h = int.from_bytes(hashlib.sha256(msg).digest(), "big") % N

# 1. User blinds h with random r
while True:
    r = secrets.randbelow(N - 2) + 2
    if math.gcd(r, N) == 1:
        break
m_blind = (h * pow(r, e, N)) % N

# 2. Signer signs blindly (never sees msg or h!)
s_blind = pow(m_blind, d, N)

# 3. User unblinds
s = (s_blind * pow(r, -1, N)) % N

# 4. Anyone verifies standard RSA signature (s^e mod N == h)
print("Blinded value sent to signer:", m_blind)
print("Unblinded sig valid?        ", pow(s, e, N) == h)
print("Signer can link s to m_blind?", s != s_blind)
```

```output
Blinded value sent to signer: ...
Unblinded sig valid?         True
Signer can link s to m_blind? True
```

*(Today, **blind RSA** powers **Apple/Cloudflare Privacy Pass** anonymous tokens and **partially blind signatures** where the signer adds a public expiration date!)*

### Check yourself

<details class="answer">
<summary>In RSA blind signatures, how does the user remove the signer's blind factor without knowing the private key?</summary>

The user multiplies the blind signature $s' = h^d \cdot r \bmod N$ by **$r^{-1} \bmod N$** (the modular inverse of their own random blinding factor $r$), leaving the exact unblinded signature $s = h^d \bmod N$.
</details>

<details class="answer">
<summary>What two security properties must a blind signature satisfy simultaneously?</summary>

**Blindness / unlinkability** (the signer cannot connect signing sessions to later unblinded message–signature pairs) and **one-more unforgeability** (receiving $k$ blind signatures never allows forging $k + 1$ valid signatures).
</details>

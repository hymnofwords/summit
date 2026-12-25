---
id: PUB-05.03
title: "From proof to signature: Schnorr"
level: L6
hard: true
prereqs: [PUB-05.02]
cues: ["Schnorr signature", "Fiat-Shamir", "identification protocol", "zero knowledge idea"]
---

The prover knows $x$ with public $y = g^x$.

1. **Commit:** pick random $r$, send $t = g^r$.
2. **Challenge:** the verifier sends random $c$.
3. **Respond:** send $s = r + cx \bmod q$.

Check $g^s = t \cdot y^c$. A cheater who knew $c$ in advance could choose $s$ first and compute $t$ to fit, so the challenge must come **after** the commitment. Replace the questioner by a hash of $t$ and the message (**Fiat–Shamir**) and you have a signature.

#### Example

```python
import hashlib, secrets
q = 1000003
p = next(q * k + 1 for k in range(2, 1000) if pow(2, q * k, q * k + 1) == 1 and all((q * k + 1) % d for d in range(2, 40000)))
g = next(pow(h, (p - 1) // q, p) for h in range(2, 100) if pow(h, (p - 1) // q, p) != 1)
x = secrets.randbelow(q)
y = pow(g, x, p)

r, c = secrets.randbelow(q), 424242
t = pow(g, r, p)
s = (r + c * x) % q
print(pow(g, s, p) == t * pow(y, c, p) % p)

known_c, fake_s = 777, 555
fake_t = pow(g, fake_s, p) * pow(y, -known_c, p) % p
print(pow(g, fake_s, p) == fake_t * pow(y, known_c, p) % p)

def H(t, m):
    return int.from_bytes(hashlib.sha256(b'%d|' % t + m).digest(), 'big') % q
t = pow(g, r, p)
sig = (t, (r + H(t, b'hello') * x) % q)
print(pow(g, sig[1], p) == sig[0] * pow(y, H(sig[0], b'hello'), p) % p)
```

```output
True
True
True
```

The second line is a cheat that passed because the challenge was known early.

> [!watch] Hashing without the public commitment or message
> Then signatures can be forged.

> [!watch] Reusing r
> Two answers give x.

### Check yourself

<details class="answer">
<summary>Why must c come after t?</summary>

Otherwise t can be built to fit c without knowing x.
</details>

<details class="answer">
<summary>What plays the verifier's role in the signature?</summary>

A hash function.
</details>

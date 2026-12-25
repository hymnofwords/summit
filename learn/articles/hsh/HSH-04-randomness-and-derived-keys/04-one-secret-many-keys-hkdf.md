---
id: HSH-04.04
title: "One secret, many keys: HKDF"
level: L4
hard: false
prereqs: [HSH-04.03]
cues: ["HKDF", "extract and expand", "key separation", "context string"]
---

One key, one job. **HKDF** turns a secret (say, from a key exchange) into as many keys as needed.

1. **Extract:** $PRK = HMAC(salt, secret)$ concentrates its entropy.
2. **Expand:** chain HMACs over a **context** label to produce output. Different labels give unrelated keys.

It is for secrets that already have high entropy, not for passwords.

#### Example: HKDF, checked against RFC 5869 test 1

```python
import hmac, hashlib
def hkdf(ikm, salt, info, length):
    prk = hmac.new(salt, ikm, hashlib.sha256).digest()
    out, t, i = b'', b'', 1
    while len(out) < length:
        t = hmac.new(prk, t + info + bytes([i]), hashlib.sha256).digest()
        out, i = out + t, i + 1
    return out[:length]

okm = hkdf(bytes([11] * 22), bytes(range(13)), bytes(range(0xf0, 0xfa)), 42)
print(okm.hex())
print(hkdf(b'x' * 32, b's', b'encrypt', 32) != hkdf(b'x' * 32, b's', b'mac', 32))
```

```output
3cb25f25faacd57a90434f64d0362f2a2d2d0a90cf1a5a4c5db02d56ecc4c5bf34007208d5b887185865
True
```

It matches the published output beginning 3cb25f25faacd57a.

> [!watch] Reusing the raw secret for two purposes
> Derive separate keys.

### Check yourself

<details class="answer">
<summary>What does the context string do?</summary>

Separates keys by purpose.
</details>

<details class="answer">
<summary>Is HKDF right for passwords?</summary>

No, they need a slow function.
</details>

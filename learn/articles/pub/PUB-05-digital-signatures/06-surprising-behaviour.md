---
id: PUB-05.06
title: "Surprising behaviour"
level: L5
hard: false
prereqs: [PUB-05.05]
cues: ["signature malleability", "key substitution", "strong unforgeability", "ECDSA malleable"]
---

A secure scheme stops forging signatures on **new** messages. It may still allow:

- **Malleability:** in ECDSA, if $(r, s)$ is valid then so is $(r, n - s)$. Systems that used the signature as a transaction identifier were confused by this.
- **Key substitution:** someone can construct a different public key under which your signature also verifies, and claim it as theirs.

Fixes: accept only the smaller $s$, never identify a thing by its signature bytes, and include the signer's public key or name in what is signed.

#### Example: the second signature

```python
q = 1000003
p = next(q * k + 1 for k in range(2, 1000) if pow(2, q * k, q * k + 1) == 1 and all((q * k + 1) % d for d in range(2, 40000)))
g = next(pow(h, (p - 1) // q, p) for h in range(2, 100) if pow(h, (p - 1) // q, p) != 1)
x, k, z = 123456, 7777, 424242
y = pow(g, x, p)

def fold(point):
    return min(point, pow(point, -1, p)) % q

r = fold(pow(g, k, p))
s = pow(k, -1, q) * (z + r * x) % q

def verify(r, s):
    w = pow(s, -1, q)
    return fold(pow(g, z * w % q, p) * pow(y, r * w % q, p) % p) == r

print(verify(r, s), verify(r, (-s) % q), s != (-s) % q)
```

```output
True True True
```

`fold` treats a number and its inverse as one, just as ECDSA reads only the x coordinate of a point, which a point and its negative share.

> [!watch] Using a signature as a unique identifier
> Hash the signed content instead.

### Check yourself

<details class="answer">
<summary>Did the second signature need the private key?</summary>

No.
</details>

<details class="answer">
<summary>Is this a forgery of a new message?</summary>

No, the message is the same.
</details>

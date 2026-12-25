---
id: HSH-03.03
title: "HMAC, KMAC and the length-extension attack"
level: L5
hard: true
prereqs: [HSH-03.02]
cues: ["length extension attack", "why HMAC", "KMAC", "secret prefix MAC"]
---

It is tempting to use $H(K, m)$ (key followed by message). With SHA-2 that is broken: the digest **is** the internal state after processing the key and message, so anyone can resume from it and append more, without knowing $K$.

**HMAC** hashes twice with two keys derived from one:
$$HMAC = H\big((K \oplus opad),\ H((K \oplus ipad), m)\big)$$
The commas mean "joined end to end". The outer hash hides the inner state. SHA-3's hidden capacity prevents extension, so **KMAC** is simpler.

#### Example: extend without the key

A toy chained hash shows the whole attack.

```python
def chain(data, state=1):
    for b in data:
        state = (state * 131 + b) % (2**61 - 1)
    return state

def server_tag(msg):
    return chain(b'topsecret' + msg)

seen = server_tag(b'user=ann')
forged_tag = chain(b'&admin=1', state=seen)
print(forged_tag == server_tag(b'user=ann&admin=1'))
```

```output
True
```

With real SHA-256 the attacker also has to add the original padding, which appears inside the forged message, and guess the key length.

HMAC, checked against the definition:

```python
import hmac, hashlib
key, msg = b'k' * 20, b'hello'
k = key + bytes(64 - len(key))
inner = hashlib.sha256(bytes(x ^ 0x36 for x in k) + msg).digest()
mine = hashlib.sha256(bytes(x ^ 0x5C for x in k) + inner).hexdigest()
print(mine == hmac.new(key, msg, hashlib.sha256).hexdigest())
```

```output
True
```

> [!watch] H(key + message) with SHA-1 or SHA-2
> Extendable. Use HMAC.

### Check yourself

<details class="answer">
<summary>Why does the outer hash stop extension?</summary>

The attacker never sees a state they can continue from.
</details>

<details class="answer">
<summary>Why can SHA-3 use a key prefix safely?</summary>

Part of its state is never output.
</details>

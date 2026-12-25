---
id: KEY-05.05
title: "The Double Ratchet"
level: L6
hard: false
prereqs: [KEY-05.04]
cues: ["double ratchet", "symmetric ratchet", "DH ratchet", "post compromise security", "skipped messages"]
---

**Symmetric ratchet:** each message key comes from a chain key that is then hashed forward and the old one deleted. A thief cannot go backwards.

**Diffie–Hellman ratchet:** with each reply the sender includes a new public key; a fresh shared value is mixed into the root. A thief who copied the state is locked out after the next exchange they cannot see. Lost or late messages are handled by storing a few skipped keys.

#### Example: lose a state, then heal

```python
import hashlib
H = lambda *a: hashlib.sha256(b'|'.join(a)).digest()

root = b'from X3DH'
chain = H(root, b'chain')
stolen = None
keys = []
for i in range(3):
    keys.append(H(chain, b'msg'))
    chain = H(chain, b'next')
    if i == 0:
        stolen = chain

print(H(stolen, b'msg') == keys[1], H(stolen, b'msg') == keys[0])

p, g = 2**127 - 1, 3
fresh_secret = pow(pow(g, 987654321, p), 123456789, p)
root = H(root, fresh_secret.to_bytes(16, 'big'))
new_key = H(H(root, b'chain'), b'msg')
thief = H(H(H(b'from X3DH', b'chain'), b'chain'), b'msg')
print(new_key != thief)
```

```output
True False
True
```

The thief reads later messages in the same chain and no earlier ones. After a new exchange they are out. Signal added a post-quantum third ratchet in October 2025.

> [!watch] Keeping old message keys for convenience
> Forward secrecy is lost.

### Check yourself

<details class="answer">
<summary>Which ratchet protects past messages?</summary>

The symmetric one.
</details>

<details class="answer">
<summary>Which restores security after a leak?</summary>

The Diffie–Hellman one.
</details>

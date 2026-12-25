---
id: KEY-02.06
title: "Authenticated exchange and groups"
level: L6
hard: false
prereqs: [KEY-02.05]
cues: ["station to station protocol", "conference key distribution", "broadcast encryption", "COMSET"]
---

**Station-to-Station:** Diffie–Hellman, with each side signing both public values and sending the signature encrypted under the new key. It is the shape of modern handshakes. **COMSET** was a European public-key login design. **Fortified negotiation** and interlocked forms resist a middleman without certificates to a degree.

**Conference keys** give a group one key. **Secret broadcasting** sends one message that only chosen readers can open. A 1989 scheme built this from the Chinese remainder theorem and was later shown to leak.

#### Example: broadcast to any subset

```python
import hashlib, secrets
personal = {name: secrets.token_bytes(32) for name in 'abcdefghij'}
def xor(k, pad):
    return bytes(x ^ y for x, y in zip(k, hashlib.sha256(pad).digest()))

session = secrets.token_bytes(32)
nonce = secrets.token_bytes(8)
chosen = 'acf'
header = {n: xor(session, personal[n] + nonce) for n in chosen}

def open_(name):
    return name in header and xor(header[name], personal[name] + nonce) == session

print([n for n in personal if open_(n)])
```

```output
['a', 'c', 'f']
```

Simple and safe: one wrapped copy per reader. Cleverer schemes shorten the header and are far easier to get wrong.

> [!watch] Removing a member without changing the key
> They can still read.

### Check yourself

<details class="answer">
<summary>What do both sides sign in Station-to-Station?</summary>

Both public values.
</details>

<details class="answer">
<summary>Cost of this broadcast header for n readers?</summary>

n wrapped keys.
</details>

---
id: HSH-01.03
title: "What hashes are used for"
level: L3
hard: false
prereqs: [HSH-01.02]
cues: ["commitment scheme", "subresource integrity", "content addressing", "BitTorrent", "onion address"]
---

- **Commitment:** publish the digest of your choice plus random bytes; reveal both later. It binds you and hides the choice.
- **Web script checking:** a page lists the digest of a script from another server, and the browser refuses a changed file.
- **File sharing:** BitTorrent checks each piece by digest.
- **Addresses:** Tor onion addresses are built from a public key.
- **Content addressing and deduplication:** name data by its digest; identical data is stored once.

#### Example: a coin flip by post

```python
import hashlib, secrets
def commit(choice):
    nonce = secrets.token_bytes(16)
    return hashlib.sha256(nonce + choice).hexdigest(), nonce

def check(digest, nonce, choice):
    return hashlib.sha256(nonce + choice).hexdigest() == digest

c, nonce = commit(b'heads')
print(check(c, nonce, b'heads'), check(c, nonce, b'tails'))
```

```output
True False
```

The random bytes matter: without them the other side hashes "heads" and "tails" and knows your choice.

> [!watch] Committing without randomness
> Small choices can be guessed.

### Check yourself

<details class="answer">
<summary>What two things must a commitment do?</summary>

Hide the value and bind the sender to it.
</details>

<details class="answer">
<summary>Why does content addressing detect corruption?</summary>

The name is the digest, so damaged data no longer matches it.
</details>

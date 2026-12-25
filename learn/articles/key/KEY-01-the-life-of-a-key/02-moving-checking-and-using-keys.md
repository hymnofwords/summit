---
id: KEY-01.02
title: "Moving, checking and using keys"
level: L4
hard: false
prereqs: [KEY-01.01]
cues: ["key distribution", "key encrypting key", "split knowledge", "key check value", "key separation"]
---

- A **key-encrypting key** protects other keys in transit, so only one has to be delivered by hand.
- **Splitting** sends parts over different routes; with XOR shares all parts are needed, and any fewer reveal nothing.
- In large networks a central server or public keys avoid one key per pair.
- **Error detection:** a transferred key carries a check value so a typing mistake is caught.
- **Key separation:** bind each key to one use, so an encryption key cannot sign.

#### Example: split a key and check it

```python
import secrets, hashlib, hmac
key = secrets.token_bytes(16)
a, b = secrets.token_bytes(16), secrets.token_bytes(16)
c = bytes(k ^ x ^ y for k, x, y in zip(key, a, b))
back = bytes(x ^ y ^ z for x, y, z in zip(a, b, c))

def check_value(k):
    return hmac.new(k, b'key check', hashlib.sha256).hexdigest()[:6]

print(back == key, check_value(back) == check_value(key))
print(bytes(x ^ y for x, y in zip(a, b)) == key)
```

```output
True True
False
```

The check value confirms the right key without revealing it. It does let a guesser test guesses, which is fine for a random key and dangerous for a password.

> [!watch] Sending key and data by the same route
> One interception gets both.

### Check yourself

<details class="answer">
<summary>With three XOR shares, what do two reveal?</summary>

Nothing.
</details>

<details class="answer">
<summary>What is key separation?</summary>

Each key has one purpose.
</details>

---
id: SYM-05.02
title: "The AEAD interface"
level: L4
hard: false
prereqs: [SYM-05.01]
cues: ["AEAD", "associated data", "nonce", "authentication tag", "decrypt fails"]
---

- **Key:** random, secret.
- **Nonce:** unique for every message under that key; usually not secret.
- **Associated data:** sent in the clear but protected, such as a header or recipient.
- **Tag:** checked on decryption. Any change to nonce, data or ciphertext gives an error and no plaintext.

#### Example: the shape of the interface

```python
import hashlib, hmac
def stream(key, nonce, n):
    return hashlib.shake_256(b'enc' + key + nonce).digest(n)

def mac(key, nonce, ad, ct):
    body = len(ad).to_bytes(8, 'big') + ad + ct
    return hmac.new(key, b'mac' + nonce + body, hashlib.sha256).digest()[:16]

def seal(key, nonce, pt, ad):
    ct = bytes(a ^ b for a, b in zip(pt, stream(key, nonce, len(pt))))
    return ct, mac(key, nonce, ad, ct)

def open_(key, nonce, ct, tag, ad):
    if not hmac.compare_digest(tag, mac(key, nonce, ad, ct)):
        return None
    return bytes(a ^ b for a, b in zip(ct, stream(key, nonce, len(ct))))

k, n = b'K' * 32, b'0001'
ct, t = seal(k, n, b'see you at 5', b'to:bob')
print(open_(k, n, ct, t, b'to:bob'))
print(open_(k, n, ct, t, b'to:eve'), open_(k, n, ct[:-1] + b'?', t, b'to:bob'))
```

```output
b'see you at 5'
None None
```

Python's standard library has no AES, so this builds the same interface from hashes, to show how it behaves. In real code call AES-GCM or ChaCha20-Poly1305 from a maintained library.

> [!watch] Using plaintext before the tag is checked
> Release nothing until it verifies.

### Check yourself

<details class="answer">
<summary>Is associated data secret?</summary>

No, only protected from change.
</details>

<details class="answer">
<summary>Can AEAD stop a replay?</summary>

Not alone. Check message numbers.
</details>

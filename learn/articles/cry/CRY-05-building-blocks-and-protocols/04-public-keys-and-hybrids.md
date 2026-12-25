---
id: CRY-05.04
title: "Public keys and hybrid systems"
level: L2
hard: false
prereqs: [CRY-05.03]
cues: ["hybrid encryption", "session key", "why not encrypt everything with RSA", "textbook RSA guessing attack"]
---

With public keys, Bob publishes one key and keeps the other. Anyone can send to him. Public-key operations are slow, so real systems are **hybrid**:

1. Alice gets Bob's public key.
2. She makes a random **session key**.
3. She encrypts the message with the session key, and the session key with Bob's public key.
4. Bob recovers the session key, then the message.

The session key exists only for this message or connection, so there is less to steal.

![A random session key encrypts the message; Bob's public key encrypts only the session key.](img/hybrid.svg)

### Guessing the plaintext

Anyone holds the public key, so anyone can encrypt guesses. If the message is "yes" or "no" and encryption has no randomness, the watcher encrypts both and compares.

#### Example

```python
n, e = 3233, 17
def enc(word):
    return [pow(b, e, n) for b in word.encode()]

sent = enc('no')
print([w for w in ('yes', 'no') if enc(w) == sent])
```

```output
['no']
```

The answer is revealed with no private key. Real schemes add random padding so the same message encrypts differently every time.

The other open question is **whose key this is**. If Mallory swaps it, the hybrid protects a conversation with Mallory ([[CRY-01.03]]).

> [!watch] Textbook public-key encryption
> Use a standard scheme with randomised padding, from a library.

### Check yourself

<details class="answer">
<summary>Which part of a hybrid message uses public-key encryption?</summary>

Only the short session key.
</details>

<details class="answer">
<summary>Why must encryption be randomised?</summary>

So guesses cannot be tested by re-encrypting.
</details>

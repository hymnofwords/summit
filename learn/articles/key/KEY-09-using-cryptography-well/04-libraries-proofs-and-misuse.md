---
id: KEY-09.04
title: "Libraries, proofs and misuse"
level: L4
hard: false
prereqs: [KEY-09.03]
cues: ["choose a crypto library", "misuse resistant API", "formal verification", "code review"]
---

Choose a library that is maintained, widely used and **hard to misuse**: it picks nonces and algorithms for you (libsodium and Tink are examples). Some libraries now include **formally verified** code. Read the standard's security considerations. AI tools can find mistakes in review; they can also write confident wrong code, so test against published vectors.

#### Example: repair six misuses

```python
fixes = [('random.random() for a token', 'secrets.token_urlsafe()'),
         ('SHA-256 of a password', 'Argon2id with a salt'),
         ('AES-ECB for records', 'AEAD mode'),
         ('same nonce every message', 'unique nonce per key'),
         ('== to compare tags', 'constant-time compare'),
         ('certificate checks off', 'leave them on and fix the certificate')]
for bad, good in fixes:
    print(f'{bad:30} -> {good}')
```

```output
random.random() for a token    -> secrets.token_urlsafe()
SHA-256 of a password          -> Argon2id with a salt
AES-ECB for records            -> AEAD mode
same nonce every message       -> unique nonce per key
== to compare tags             -> constant-time compare
certificate checks off         -> leave them on and fix the certificate
```

Put these six on any review checklist.

> [!watch] A wrapper that offers every option
> Each option is a chance to choose wrongly.

### Check yourself

<details class="answer">
<summary>What makes an interface misuse resistant?</summary>

Safe choices are automatic and unsafe ones are hard or impossible.
</details>

<details class="answer">
<summary>How do you test an implementation?</summary>

Against published test vectors, plus failure cases.
</details>

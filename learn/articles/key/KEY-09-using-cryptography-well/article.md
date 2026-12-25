## The 60-second version

Start from what you protect and from whom. Prefer a complete standard protocol to primitives, a high-level library to a low-level one, and defaults to cleverness. Compress with care, encrypt at the right places, and remember that most breaches go round the cryptography through people, bugs, stolen keys and forgotten copies.

![Start from the threat, pick a standard protocol, then a library, then review.](img/idea.svg)

## Use this when

You are about to add security to a real project, or to review someone else's.

**Not this topic:** threat modelling in depth is [[SEC-01]].

### What happens on a new laptop?

A notes app encrypts and decrypts a sample perfectly on the developer's laptop. A student reinstalls the app months later. What else must survive for the original notes to open?

The app needs access to the right key and the information required to interpret the saved format, including any nonce and authentication tag. A useful test saves a note, closes the app and restores it in a clean installation using the intended recovery process. That tests the whole design beyond a single successful round trip.

## When you're stuck on a problem like this

Ask first whether a standard tool already does the whole job: TLS for connections, a password manager or Argon2id for passwords, a file encryption tool for files.

<details class="answer">
<summary>An app opens a file created today. What second file would make the compatibility test more useful?</summary>

Try a fixture saved by an earlier supported release. It checks that the reader recognises older version fields, obtains the appropriate key and interprets the stored data correctly. A new file exercises only the current writer's choices.
</details>

## Cheat card

| need | default choice |
|---|---|
| connection | TLS 1.3 |
| data at rest | AES-GCM or ChaCha20-Poly1305 |
| passwords | Argon2id, passkeys |
| signatures | Ed25519 |
| key exchange | X25519, hybrid with ML-KEM |
| hashing | SHA-256 or SHA-3 |

## The 60-second version

**Authenticated encryption** (AEAD) encrypts and seals in one step. Give it a key, a never-repeated **nonce**, the plaintext and any visible **associated data**. Decryption returns everything or an error. Use AES-GCM or ChaCha20-Poly1305 from a library. Replays and ordering remain your job.

![Key, nonce, plaintext and associated data go in, ciphertext and tag come out.](img/idea.svg)

## Use this when

You encrypt anything new.

**Not this topic:** raw modes are [[SYM-04]].

### What should a failed tag look like?

An app receives an encrypted note and a tag. The library reports that authentication failed. Should the app display the first line if it looks like ordinary English?

Treat the whole note as unverified. A readable fragment proves very little about whether the message is intact. The application should handle the failure without displaying or acting on the contents. With a successful check, it can also rely on any associated data covered by the tag, even though those fields may be visible.

## When you're stuck on a problem like this

Design in this order: key, nonce, associated data, ordering, limits. Write down how the receiver rejects an old or swapped message, and when the key is changed. Test the failure path as carefully as the success path.

<details class="answer">
<summary>Can the recipient read associated data before verification finishes?</summary>

Associated data can travel in the clear. Seeing a label and being entitled to trust it are separate steps. The recipient needs successful authentication before relying on the label as part of the protected message.
</details>

## Cheat card

| scheme | note |
|---|---|
| AES-GCM | fast with hardware, nonce reuse is severe |
| ChaCha20-Poly1305 | fast without hardware |
| AES-GCM-SIV | survives nonce mistakes better |
| XTS | disks, no integrity |

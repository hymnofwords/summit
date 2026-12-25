## The 60-second version

A mode says how a block cipher covers a long message. **ECB** leaks patterns. **CBC** chains blocks and lets attackers flip bits. **CTR** makes a stream and must never repeat a nonce. None of these detects tampering: use an authenticated mode ([[SYM-05]]).

![In CBC each plaintext block is mixed with the previous ciphertext block before encryption.](img/idea.svg)

## Use this when

You see encrypted data longer than 16 bytes.

**Not this topic:** the block cipher itself is [[SYM-03]].

### How does a whole file fit?

A photo has thousands of bytes, while the AES diagram shows room for only sixteen. Does the camera need a different cipher each time the photo gets bigger?

A mode describes how repeated uses of the block operation handle a longer message. Think of the block size as the width of a processing step. The mode specifies how those steps fit together and what extra information travels with the result. A file format also needs to record which agreed scheme the reader should use.

## When you're stuck on a problem like this

1. Repeated ciphertext blocks suggest ECB.
2. Does the server report bad padding differently? That is an oracle.
3. Is an IV or nonce reused?

<details class="answer">
<summary>Why might two files containing the same amount of text occupy different amounts of space after encryption?</summary>

One format may include a version field, a key identifier or padding that the other omits. Count the stored fields separately before attributing the difference to the underlying block operation.
</details>

## Cheat card

| mode | IV or nonce | main danger |
|---|---|---|
| ECB | none | patterns, block moving |
| CBC | unpredictable IV | bit flipping, padding oracle |
| CTR | never repeat | keystream reuse, bit flipping |

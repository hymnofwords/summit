## The 60-second version

Each key bit doubles brute force. Collisions cost only half the bits. Public keys need to be much longer than cipher keys because smarter attacks exist. Hard in the worst case is not the same as hard for a random key.

![Security level 128 bits matches a 128-bit cipher key, a 256-bit hash, a 3072-bit RSA key and a 256-bit curve.](img/levels.svg)

## Use this when

You choose a key or hash size, or someone claims that something is "unbreakable".

**Not this topic:** how each algorithm works is covered in its own topic.

### How long must a secret last?

Compare tomorrow's surprise quiz with a private journal someone hopes to keep confidential for decades. Both files are one page long. Would you give them the same protection plan?

The quiz loses most of its sensitivity once it begins. The journal may pass through several devices, backups and software upgrades. Its owner needs a plan for recovering access and moving to supported protection over time. A useful first question is when disclosure would stop causing harm. File size tells you very little about that.

## When you're stuck on a problem like this

1. Decide how long the secret must last and who wants it.
2. Pick a security level: 128 bits is the normal choice.
3. Read the matching sizes from the table.
4. Check the method has no known shortcut and is still recommended.

<details class="answer">
<summary>Why might a team need a migration date before a document becomes public?</summary>

A document due for release in ten years may depend on software supported for only three. The team needs time to move the protected records and verify recovery while the old system still works.
</details>

## Cheat card

| need | size |
|---|---|
| cipher key | 128 or 256 bits |
| hash | 256 bits |
| RSA | 3072 bits or more |
| curve | 256 bits |

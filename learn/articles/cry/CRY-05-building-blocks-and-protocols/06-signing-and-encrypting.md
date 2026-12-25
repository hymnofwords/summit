---
id: CRY-05.06
title: "Signing and encrypting together"
level: L4
hard: true
prereqs: [CRY-05.05]
cues: ["sign then encrypt", "encrypt then sign", "resend attack", "receipt attack", "separate keys for signing"]
---

To get secrecy and proof together, Alice **signs, then encrypts** to Bob. If she encrypted first and signed outside, anyone could strip her signature and add their own.

Signing first is not enough alone. Bob can re-encrypt the signed message to Carol, who then believes Alice wrote to her. So put the **recipient's name** and a timestamp inside what is signed.

### The resend attack

Suppose one key pair both encrypts and signs, signing being the reverse of encrypting, as in bare RSA. Bob automatically returns a signed receipt. Mallory records Alice's message, sends it to Bob as their own, and Bob "decrypts, checks" and returns a receipt of the resulting nonsense. Mallory undoes their own key and Bob's from that receipt and reads Alice's message.

![Mallory replays Alice's message to Bob, and Bob's automatic receipt gives the secret back.](img/resend.svg)

#### Example: the heart of it

With one bare RSA pair, "signing" a ciphertext is the same operation as decrypting it.

```python
n, e, d = 3233, 17, 2753
secret = 1234
ciphertext = pow(secret, e, n)
receipt = pow(ciphertext, d, n)
print(receipt == secret)
```

```output
True
```

Anyone who gets Bob to sign a captured ciphertext gets the plaintext. Repairs: separate key pairs for signing and encryption, sign hashes with proper padding, include names and times, and never sign or decrypt arbitrary data and send back the result. Public-key directories must be protected too, or a swapped key undoes everything.

> [!watch] One key pair for both jobs
> Keep them separate.

> [!watch] Automatic receipts for gibberish
> Reply only after the message verifies and makes sense.

### Check yourself

<details class="answer">
<summary>Why put the recipient's name inside the signature?</summary>

So the signed message cannot be passed on as if written to someone else.
</details>

<details class="answer">
<summary>What makes the resend attack possible?</summary>

The same key and inverse operations for signing and decrypting, plus an automatic reply.
</details>

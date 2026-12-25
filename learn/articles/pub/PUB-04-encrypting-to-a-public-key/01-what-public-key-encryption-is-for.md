---
id: PUB-04.01
title: "What public-key encryption is for"
level: L4
hard: false
prereqs: []
cues: ["public key encryption interface", "size limit of RSA", "why hybrid"]
---

The interface has three parts: generate a key pair, encrypt with the public key, decrypt with the private key. In practice it is limited: RSA-2048 with OAEP takes at most 190 bytes, and it is slow. So it is used to deliver a **key**, not the data.

#### Example: how little fits

```python
def oaep_max(bits, hash_bytes=32):
    return bits // 8 - 2 * hash_bytes - 2

for bits in (2048, 3072, 4096):
    print(bits, oaep_max(bits))
print((3_000_000 + 189) // 190, 'RSA operations for a 3 MB photo')
```

```output
2048 190
3072 318
4096 446
15790 RSA operations for a 3 MB photo
```

And that would still give no integrity across the pieces.

> [!watch] Chopping a file into RSA blocks
> Slow, and blocks can be reordered.

### Check yourself

<details class="answer">
<summary>Who can encrypt to you?</summary>

Anyone with your public key.
</details>

<details class="answer">
<summary>So does a decrypted message prove who sent it?</summary>

No.
</details>

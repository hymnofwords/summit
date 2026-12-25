---
id: CRY-02.01
title: "Hiding the message itself: steganography"
level: L1
hard: false
prereqs: [CRY-01.01]
cues: ["steganography", "hide a message in an image", "least significant bit", "invisible ink", "difference between steganography and encryption"]
---

Encryption scrambles a message, so anyone can see that a secret exists. **Steganography** hides the fact that there is a message at all. Old tricks include invisible ink, pinpricks under letters in a newspaper, and a sentence whose first letters spell something.

### Hiding in the low bits

A grey image is a list of bytes, one per pixel, from 0 to 255. Changing a byte by one is invisible to the eye. So the lowest bit of each byte can carry one bit of your message. A 1024 by 1024 picture has about a million pixels, which is room for about 128 kilobytes.

#### Example: hide and recover a word

```python
pixels = [200 + (i * 7) % 50 for i in range(32)]
bits = ''.join(format(b, '08b') for b in b'HI')
stego = [(p & ~1) | int(bit) for p, bit in zip(pixels, bits)] + pixels[len(bits):]
print(max(abs(a - b) for a, b in zip(pixels, stego)))
got = ''.join(str(p & 1) for p in stego[:16])
print(bytes(int(got[i:i + 8], 2) for i in (0, 8)).decode())
```

```output
1
HI
```

No pixel changed by more than 1, and the word came back.

### Why it is weak alone

There is no key. Anyone who knows the method reads the message, which breaks the rule from [[CRY-01.02]]. It is also detectable. Real photographs have uneven, structured low bits. A hidden message, especially an encrypted one, looks like fair coin flips. Statistics can spot the change.

The sensible use is to **encrypt first, then hide**. Even if the message is found, it cannot be read.

Another idea, **mimic functions**, disguises data so its statistics resemble ordinary text such as classified adverts. It can fool an automatic scanner, not a careful reader.

> [!watch] Calling hiding "encryption"
> Hiding protects only while nobody looks. Once found, unencrypted content is fully exposed.

> [!watch] Saving the picture as JPEG
> Lossy compression rewrites the low bits and destroys the message.

### Check yourself

<details class="answer">
<summary>What does steganography hide that encryption does not?</summary>

The existence of the message.
</details>

<details class="answer">
<summary>How many bytes can 8000 grey pixels carry, one bit each?</summary>

1000.
</details>

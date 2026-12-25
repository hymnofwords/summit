---
id: CRY-03.02
title: "The two-time pad"
level: L3
hard: false
prereqs: [CRY-03.01]
cues: ["pad reuse", "two time pad", "crib dragging", "nonce reuse", "Venona"]
---

Use a pad twice and the key cancels:

$$(P_1 \oplus K) \oplus (P_2 \oplus K) = P_1 \oplus P_2$$

What is left contains only the two messages. Both have patterns, so they can be pulled apart. **Crib dragging** guesses a word in one message, XORs it at each position and looks for readable text coming out in the other.

#### Example

```python
def xor(a, b):
    return bytes(x ^ y for x, y in zip(a, b))

key = bytes.fromhex('9f3a71c8e50b4d2a66f19b07c4')
c1 = xor(b'meet at noon.', key)
c2 = xor(b'send the gold', key)
mix = xor(c1, c2)
for i in range(len(mix) - 4):
    out = xor(mix[i:], b' the ')
    if all(chr(b).islower() or b == 32 for b in out):
        print(i, out.decode())
```

```output
4  at n
```

One candidate, at position 4, reads ` at n`. Extend the guess on both sides and both messages appear.

American analysts in the Venona project read Soviet messages because pad pages had been produced twice. The modern twin is a **repeated nonce**: a stream cipher or counter mode that reuses its "number used once" repeats its keystream, with the same result.

> [!watch] Restarting a counter after a reboot
> That repeats a keystream.

### Check yourself

<details class="answer">
<summary>What happens to the key in the XOR of the two ciphertexts?</summary>

It cancels.
</details>

<details class="answer">
<summary>If you know one message fully, what else do you learn?</summary>

The other message, and that stretch of key.
</details>

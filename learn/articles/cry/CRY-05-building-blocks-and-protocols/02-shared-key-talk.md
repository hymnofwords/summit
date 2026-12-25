---
id: CRY-05.02
title: "Talking with a shared key"
level: L1
hard: false
prereqs: [CRY-05.01]
cues: ["symmetric protocol", "shared key communication", "key distribution problem", "replay attack"]
---

The simplest protocol:

1. Alice and Bob agree on a cipher.
2. They agree on a key, secretly.
3. Alice encrypts and sends.
4. Bob decrypts.

Eve, seeing only step 3, gets ciphertext. If she hears step 2, everything is lost, so that step needs a safe route. Mallory can cut the line, repeat an old message, or send junk. Nothing in these four steps lets Bob notice an altered or repeated message, and either holder of the key can write messages in the other's name.

With $n$ people who each need private pairs, there are $n(n-1)/2$ keys.

#### Example: a replay

```python
key = 42
def seal(msg):
    return bytes(b ^ key for b in msg)

wire = seal(b'pay 10')
inbox = [wire, wire]
print([bytes(b ^ key for b in m) for m in inbox])
```

```output
[b'pay 10', b'pay 10']
```

Both copies are accepted. A counter or number used once inside each message, checked by the receiver, stops it. This XOR is a toy.

> [!watch] Believing encryption alone stops replays or edits
> Add a message seal and a sequence number.

### Check yourself

<details class="answer">
<summary>Keys for 6 people?</summary>

15.
</details>

<details class="answer">
<summary>Which step is the weak one?</summary>

Agreeing the key.
</details>

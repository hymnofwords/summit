---
id: PUB-01.02
title: "The person in the middle"
level: L4
hard: false
prereqs: [PUB-01.01]
cues: ["man in the middle attack", "interlock protocol", "authenticated key exchange"]
---

Mallory sits between them. She answers Alice with her own value and Bob with another. Now there are two secrets, and she shares both. She decrypts, reads or changes, re-encrypts and forwards. Neither side sees anything odd.

The **interlock** idea sends each message in two halves that are useless alone, forcing an interceptor to invent messages. It helps only if the two can spot invented content. The real cure is **authentication**: sign the public values with keys the other side already trusts.

#### Example

```python
p, g = 2**61 - 1, 3
a, b, m1, m2 = 1234567, 7654321, 1111, 2222
A, B = pow(g, a, p), pow(g, b, p)
M1, M2 = pow(g, m1, p), pow(g, m2, p)
alice = pow(M1, a, p)
bob = pow(M2, b, p)
print(alice == bob)
print(alice == pow(A, m1, p), bob == pow(B, m2, p))
```

```output
False
True True
```

Alice and Bob do not share a key, and Mallory holds both.

> [!watch] Exchanging keys and assuming you know with whom
> Without authentication you do not.

### Check yourself

<details class="answer">
<summary>How many shared secrets exist after the attack?</summary>

Two, one on each side.
</details>

<details class="answer">
<summary>What fixes it?</summary>

Authenticated public values.
</details>

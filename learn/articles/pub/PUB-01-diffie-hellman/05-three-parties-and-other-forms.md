---
id: PUB-01.05
title: "Three parties, no exchange and other forms"
level: L5
hard: false
prereqs: []
cues: ["three party Diffie Hellman", "Hughes", "Shamir three pass", "static key agreement"]
---

- **Three or more:** pass values round, each adding their exponent, until all hold $g^{abc}$.
- **No exchange:** if everyone publishes $g^x$ in a directory, any pair can compute $g^{xy}$ with no messages. It is static, so there is no forward secrecy.
- **Hughes:** Alice can compute the key before contacting Bob.
- **Extended forms:** other groups, including curves.
- **Shamir's three-pass:** lock, add a second lock, remove the first, remove the second. It needs locks that commute, and no shared key.

#### Example: three parties, and a broken lock

```python
p, g = 2**61 - 1, 3
a, b, c = 111, 222, 333
ab, bc, ca = pow(pow(g, a, p), b, p), pow(pow(g, b, p), c, p), pow(pow(g, c, p), a, p)
print(pow(ab, c, p) == pow(bc, a, p) == pow(ca, b, p))

message, ka, kb = 0x5EC2E7, 0xA1B2C3, 0x0F1E2D
m1 = message ^ ka
m2 = m1 ^ kb
m3 = m2 ^ ka
print(m1 ^ m2 ^ m3 == message)
```

```output
True
True
```

With XOR as the lock, a listener XORs the three passes and gets the message. Commuting is not enough.

> [!watch] Three-pass with XOR
> It gives the message away.

### Check yourself

<details class="answer">
<summary>What is lost with published static values?</summary>

Forward secrecy.
</details>

<details class="answer">
<summary>Does three-pass stop a man in the middle?</summary>

No.
</details>

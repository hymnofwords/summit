---
id: CRY-04.01
title: "Large numbers and brute force"
level: L2
hard: false
prereqs: [CRY-01.04]
cues: ["brute force time", "how long to crack a key", "128 bit security", "key length", "is 256 bit overkill"]
---

**Brute force** tries every key. With $n$ bits there are $2^n$ keys, and on average you find yours after half. It needs a little known plaintext to recognise success. It assumes the cipher has no shortcut, which is the best case for the defender.

| bits | keys | at a billion billion tries a second |
|---:|---|---|
| 56 | $7 \times 10^{16}$ | under a second |
| 80 | $1.2 \times 10^{24}$ | two weeks |
| 112 | $5 \times 10^{33}$ | hundreds of millions of years |
| 128 | $3 \times 10^{38}$ | about $10^{13}$ years |
| 256 | $1 \times 10^{77}$ | never |

That rate is far beyond one computer. It stands for an enormous, well-funded effort.

#### Example: time your own machine

```python
def years(bits, tries_per_second):
    return 2 ** (bits - 1) / tries_per_second / 31_557_600

for bits in (40, 56, 80, 128):
    print(bits, f'{years(bits, 1e9):.3g} years at a billion a second')
```

```output
40 1.74e-05 years at a billion a second
56 1.14 years at a billion a second
80 1.92e+07 years at a billion a second
128 5.39e+21 years at a billion a second
```

To measure your own speed, loop over `hashlib.sha256` for one second and count. Python manages around a million. Dedicated hardware does many billions.

### Why each bit matters

One more bit doubles the work. Hardware gets cheaper over the years, so an attacker's budget buys more bits as time passes. A secret that must last thirty years needs spare bits today.

There is also a physics limit. Flipping bits costs energy, and counting through $2^{256}$ states would need more energy than the Sun gives out in its life. So 256 bits is safe against search by any machine built from ordinary matter. It says nothing about weak algorithms or stolen keys.

**Today.** DES, with 56 bits, fell to a purpose-built public machine in 1998. The usual floor now is 112 bits of security, and 128 is normal (checked December 2026).

> [!watch] Counting key bits for a password-derived key
> If the key comes from a password, the search is over passwords, which is far smaller.

> [!watch] Thinking longer keys fix weak ciphers
> A shortcut ignores the key length.

### Check yourself

<details class="answer">
<summary>Going from 80 to 90 bits multiplies the work by what?</summary>

$2^{10} = 1024$.
</details>

<details class="answer">
<summary>Why is the average search half the keyspace?</summary>

The right key is equally likely to be anywhere in the order tried.
</details>

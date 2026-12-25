---
id: HSH-02.02
title: "MD4, MD5 and SHA: rise and fall"
level: L5
hard: false
prereqs: [HSH-02.01]
cues: ["MD5 broken", "SHA-1 collision", "chosen prefix collision", "forged certificate"]
---

**MD4** was designed for speed and fell quickly. **MD5** strengthened it, and by 1996 weaknesses in its compression function were known; in 2004 full collisions were found, and today they take seconds. **SHA** (1993) was revised to **SHA-1** in 1995; a public collision came in 2017 and a **chosen-prefix** one, far more dangerous, in 2020. NIST plans to end SHA-1 use by the end of 2030.

A chosen-prefix collision lets the attacker pick two different meaningful beginnings and make them collide. That was used to forge a certificate authority's certificate (2008), and a related technique helped the Flame malware pose as signed software.

#### Example: why a shared ending keeps a collision

In a chained hash, once two states match, the same later blocks keep them matching.

```python
def toy(msg, state=7):
    for b in msg:
        state = (state * 31 + b) % 1009
    return state

a = next(bytes([x, y]) for x in range(256) for y in range(256) if (x, y) != (1, 2) and toy(bytes([x, y])) == toy(bytes([1, 2])))
b = bytes([1, 2])
print(toy(a) == toy(b), toy(a + b' pay 100') == toy(b + b' pay 100'))
```

```output
True True
```

So one collision in a prefix gives any number of colliding documents.

> [!watch] "MD5 is fine for this, nobody will attack it"
> Choose a sound hash; it costs nothing.

### Check yourself

<details class="answer">
<summary>What makes chosen-prefix worse than a plain collision?</summary>

The attacker controls the meaningful starts of both files.
</details>

<details class="answer">
<summary>Is SHA-256 broken?</summary>

No.
</details>

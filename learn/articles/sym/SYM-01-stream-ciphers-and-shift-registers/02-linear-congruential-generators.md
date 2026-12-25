---
id: SYM-01.02
title: "Linear congruential generators"
level: L3
hard: false
prereqs: [SYM-01.01]
cues: ["linear congruential generator", "predict random numbers", "LCG break", "Mersenne not secure"]
---

A **linear congruential generator** computes $X_n = (aX_{n-1} + b) \bmod m$. With well-chosen constants its period is $m$. It is fast and fine for simulations. It is **not** secret: three consecutive outputs usually give away $a$ and $b$.

The differences remove $b$: $X_2 - X_1 = a(X_1 - X_0) \bmod m$.

#### Example: recover and predict

```python
m, a, b = 2**31 - 1, 48271, 12820
x = [123456]
for _ in range(4):
    x.append((a * x[-1] + b) % m)

found_a = (x[2] - x[1]) * pow(x[1] - x[0], -1, m) % m
found_b = (x[1] - found_a * x[0]) % m
print(found_a, found_b)
print((found_a * x[3] + found_b) % m == x[4])
```

```output
48271 12820
True
```

Here $m$ is known and prime, so the inverse exists. Attacks also work when $m$ is unknown or only the top bits are shown. Combining several generators lengthens the period and does not make them secure. A language's default random function (often a different design, such as the Mersenne Twister) is predictable too.

> [!watch] Using a game random function for tokens
> Use the system's secure generator, `secrets` in Python.

### Check yourself

<details class="answer">
<summary>What is the longest possible period with modulus m?</summary>

m.
</details>

<details class="answer">
<summary>Why does a long period not mean secure?</summary>

The next value follows from a few earlier ones.
</details>

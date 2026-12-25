---
id: PUB-02.01
title: "RSA from nothing"
level: L4
hard: false
prereqs: []
cues: ["how does RSA work", "public exponent", "private exponent", "why RSA decrypts"]
---

Choose large primes $p$ and $q$. Set $n = pq$ and $\varphi = (p-1)(q-1)$. Choose $e$ coprime to $\varphi$, and compute $d = e^{-1} \bmod \varphi$. Public: $(n, e)$. Private: $d$.

It works because $c^d = m^{ed} = m^{1 + k\varphi}$, and $m^{\varphi} \equiv 1$ (Euler). The case where $m$ shares a factor with $n$ works too, by checking mod $p$ and mod $q$ separately.

Three problems: factoring $n$, finding $\varphi$ and finding $d$ are equally hard. Recovering $m$ from one ciphertext (the **RSA problem**) is no harder than these, and is not proved as hard.

#### Example: small and large

```python
p, q, e = 61, 53, 17
n, phi = p * q, (p - 1) * (q - 1)
d = pow(e, -1, phi)
c = pow(65, e, n)
print(n, d, c, pow(c, d, n))

p, q = 2**521 - 1, 2**607 - 1
n, phi = p * q, (p - 1) * (q - 1)
d = pow(65537, -1, phi)
m = int.from_bytes(b'hello rsa', 'big')
print(pow(pow(m, 65537, n), d, n) == m, n.bit_length())
```

```output
3233 2753 2790 65
True 1128
```

The big primes are famous Mersenne primes, so this key is worthless: anyone can guess them.

> [!watch] Using bare RSA on a message
> Pad it, or better, use a modern scheme.

### Check yourself

<details class="answer">
<summary>Which values are secret?</summary>

p, q, φ and d.
</details>

<details class="answer">
<summary>n = 33, e = 3. What is d?</summary>

φ = 20 and 3 × 7 = 21, so d = 7.
</details>

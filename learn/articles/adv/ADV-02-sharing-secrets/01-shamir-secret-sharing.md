---
id: ADV-02.01
title: "Shamir secret sharing (k-of-n Lagrange interpolation)"
level: L4
hard: false
prereqs: []
cues: ["Shamir", "secret sharing", "Lagrange interpolation", "finite field", "threshold", "k-of-n", "perfect secrecy"]
---

> [!picture] A line, a parabola, and hidden intercepts
> Two points pin down a unique straight line; **one** point leaves *every* y-intercept equally possible. Three points pin down a unique parabola; **two** points leave *every* y-intercept equally possible! Over a finite field $\mathbb{F}_p$, that holds with **exact 100% uniform perfection**.

### How Shamir's Secret Sharing (1979) works

![Shamir 2-of-3 secret sharing line through (0, S) with three share points showing one share alone leaves infinitely many intercepts](img/overview.svg)

Choose a prime $p$ larger than both the secret $s$ and the share count $n$.

1. **Split ($k$-of-$n$):** Draw $k - 1$ uniformly random coefficients $a_1, \dots, a_{k-1} \in \mathbb{F}_p$ and form the degree-$(k-1)$ polynomial:
   $$f(x) = s + a_1 x + a_2 x^2 + \dots + a_{k-1} x^{k-1} \pmod p$$
   Hand share $i$ = **$(x_i, y_i) = (i, f(i))$** to participant $i$ ($i = 1, \dots, n$). **NEVER** use $x_i = 0$!

2. **Reconstruct from ANY $k$ shares $\{(x_1, y_1), \dots, (x_k, y_k)\}$:**
   Evaluate the unique **Lagrange interpolating polynomial at $x = 0$**:
   $$s = f(0) = \sum_{j=1}^{k} y_j \cdot \lambda_j \pmod p, \qquad \lambda_j = \prod_{\substack{m=1 \\ m \neq j}}^{k} \frac{-x_m}{x_j - x_m} \pmod p$$

3. **Why $k - 1$ shares reveal ZERO bits (proof!):** Given *any* $k - 1$ shares and *any* candidate secret $s' \in \mathbb{F}_p$, adding the point $(0, s')$ yields exactly $k$ points—which uniquely defines **one** valid degree-$(k-1)$ polynomial! Every single secret $s' \in \{0, \dots, p-1\}$ is **equally consistent** with the $k - 1$ shares!

### Working Shamir $3$-of-$5$ Secret Sharing in Python

```python
# For learning only: Shamir 3-of-5 Secret Sharing over prime field F_p.
# (In production, use audited SLIP-39 / GF(2^8) bytewise libraries.)
import secrets

P = (1 << 127) - 1  # Mersenne prime M127

def eval_poly(coeffs, x, mod):
    acc = 0
    for c in reversed(coeffs):
        acc = (acc * x + c) % mod
    return acc

def shamir_split(secret, k, n, mod=P):
    coeffs = [secret % mod] + [secrets.randbelow(mod) for _ in range(k - 1)]
    return [(x, eval_poly(coeffs, x, mod)) for x in range(1, n + 1)]

def lagrange_at_zero(shares, mod=P):
    secret = 0
    for j, (xj, yj) in enumerate(shares):
        num, den = 1, 1
        for m, (xm, _) in enumerate(shares):
            if m != j:
                num = (num * (-xm)) % mod
                den = (den * (xj - xm)) % mod
        lam = (num * pow(den, -1, mod)) % mod
        secret = (secret + yj * lam) % mod
    return secret

secret = 0xDEADBEEF_CAFEBABE
shares = shamir_split(secret, k=3, n=5)
print("Shares 1, 3, 5 reconstruct:", hex(lagrange_at_zero([shares[0], shares[2], shares[4]])))
print("Shares 2, 4, 5 reconstruct:", hex(lagrange_at_zero([shares[1], shares[3], shares[4]])))
print("Only 2 shares (GARBAGE!):  ", hex(lagrange_at_zero([shares[0], shares[1]])))
```

```output
Shares 1, 3, 5 reconstruct: 0xdeadbeefcafebabe
Shares 2, 4, 5 reconstruct: 0xdeadbeefcafebabe
Only 2 shares (GARBAGE!):   0x... (completely random!)
```

### Real-world recovery pitfalls
- **Wrong/typos in shares:** Without a checksum or VSS commitment, entering one wrong share silently outputs a random wrong secret with no error!
- **Duplicate `x` coordinates:** `(xj - xm) == 0` causes division by zero / crash.
- **Sharing in `float` / floating-point:** Rounding destroys exact reconstruction and leaks bits!
- **Sharing too short a modulus:** If $p \le s$, the secret wraps modulo $p$ and loses top bits permanently!

### Check yourself

<details class="answer">
<summary>Why is Shamir Secret Sharing unconditionally (information-theoretically) secure even against a quantum computer?</summary>

For any $k - 1$ shares and *any* possible candidate secret $s' \in \mathbb{F}_p$, there exists **exactly one** degree-$(k-1)$ polynomial passing through those $k - 1$ points plus $(0, s')$. Every possible secret is strictly equally likely regardless of computing power!
</details>

<details class="answer">
<summary>Why must you never distribute a share with x-coordinate `0`?</summary>

Because $f(0) = s$—giving a shareholder `x = 0` literally hands them the unmasked secret!
</details>

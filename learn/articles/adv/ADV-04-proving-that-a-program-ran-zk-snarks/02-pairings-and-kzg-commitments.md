---
id: ADV-04.02
title: "Bilinear pairings and KZG polynomial commitments"
level: L7
hard: true
prereqs: []
cues: ["bilinear pairing", "KZG", "Kate commitment", "BLS12-381", "BN254", "toxic waste", "homomorphic hiding"]
---

If Alice knew the random challenge point $r$ in advance, she could easily fake a polynomial passing through $r$! So how can Alice evaluate her polynomial at a **SECRET point $\tau$ she does NOT know**—and still let Bob verify it?

### 1. Bilinear Pairings (one multiplication in the exponent!)

A **bilinear pairing** is a magic map $e: G_1 \times G_2 \to G_T$ between pairing-friendly elliptic curve groups (like **`BLS12-381`** or **`BN254`**) satisfying:

$$e(a G_1,\; b G_2) = e(G_1,\; G_2)^{\,a \cdot b}$$

- **Add** secrets freely inside $G_1$: $a G_1 + b G_1 = (a + b) G_1$.
- **Multiply** **once** across $G_1$ and $G_2$ via $e(\cdot, \cdot)$!

### 2. KZG Polynomial Commitments (Kate, Zaverucha, Goldberg, 2010)

1. **Structured Reference String (SRS — Trusted Setup!):** Pick a secret random **$\tau$** (called **"toxic waste"**!), publish its encrypted powers:
   $$\text{SRS} = \bigl([1]_1, [\tau]_1, [\tau^2]_1, \dots, [\tau^d]_1,\;\; [1]_2, [\tau]_2\bigr)$$
   and **permanently destroy $\tau$**! *(Real systems use a **Multi-Party Computation ceremony** with hundreds/thousands of contributors—as long as **1 single honest person** deletes their secret share, $\tau$ is unrecoverable!)*

2. **Commit to polynomial $f(x) = \sum c_i x^i$:** Simply compute the linear combination in $G_1$:
   $$C = [f(\tau)]_1 = \sum_{i=0}^d c_i [\tau^i]_1$$
   *(Just **ONE** 48-byte elliptic-curve point—even for a million-degree polynomial!)*

3. **Open evaluation $f(z) = y$:** Compute the **quotient polynomial** $q(x) = \frac{f(x) - y}{x - z}$ (exact division exists **if and only if** $f(z) = y$!) and send the **48-byte proof $\pi = [q(\tau)]_1$**!

4. **Verify in ONE pairing check (O(1) time!):**
   $$e\bigl(C - [y]_1,\; [1]_2\bigr) \stackrel{?}{=} e\bigl(\pi,\; [\tau]_2 - [z]_2\bigr)$$
   Because $f(\tau) - y = q(\tau) \cdot (\tau - z)$!

### Toy KZG check using a scalar pairing stand-in (Python)

```python
# For learning only: illustrates exact KZG quotient & pairing check!
# (Real KZG uses elliptic-curve pairings on BLS12-381; here g^(a*b) mod p models e(aG1, bG2).)
p, q, g = 1019, 509, 4
tau = 137  # "toxic waste" -- MUST be destroyed after generating SRS!

# Polynomial f(x) = 3 + 2x + 5x^2 (mod q)
f = [3, 2, 5]
def eval_p(coeffs, x):
    return sum(c * pow(x, i, q) for i, c in enumerate(coeffs)) % q

# Commit C = g^(f(tau))
C = pow(g, eval_p(f, tau), p)

# Open at z = 4 -> y = f(4) = 3 + 8 + 80 = 91
z = 4
y = eval_p(f, z)
# Quotient q(x) = (f(x) - y) / (x - z) = 5x + 22
# Check: (5x + 22)(x - 4) + 91 = 5x^2 + 2x - 88 + 91 = 5x^2 + 2x + 3 = f(x)!
q_poly = [22, 5]
pi = pow(g, eval_p(q_poly, tau), p)

# Pairing check conceptually verifies (f(tau) - y) * 1 == q(tau) * (tau - z) mod q
lhs_exp = (eval_p(f, tau) - y) % q
rhs_exp = (eval_p(q_poly, tau) * (tau - z)) % q
print(f"C = {C}, proof pi = {pi}, y = {y}")
print("KZG pairing identity holds:", lhs_exp == rhs_exp)
```

```output
C = ..., proof pi = ..., y = 91
KZG pairing identity holds: True
```

### Check yourself

<details class="answer">
<summary>In KZG polynomial commitments, why does the prover divide `f(x) - y` by `(x - z)`?</summary>

By the **Polynomial Remainder Theorem**, $(x - z)$ divides $f(x) - y$ cleanly (leaving zero remainder!) **if and only if** $f(z) = y$. Sending a commitment to the quotient polynomial $q(x)$ lets the verifier check $f(\tau) - y = q(\tau)(\tau - z)$ with a single bilinear pairing!
</details>

<details class="answer">
<summary>What happens if a malicious party secretly learns the trusted setup value $\tau$ ("toxic waste")?</summary>

They can **break soundness completely** and **forge valid proofs for false statements** (e.g., minting unlimited fake coins in a private ledger!)—while zero-knowledge/privacy typically remains intact.
</details>

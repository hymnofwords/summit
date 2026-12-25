---
id: ADV-07.04
title: "Chaumian digital cash and double-spend detection"
level: L6
hard: true
prereqs: []
cues: ["Chaumian e-cash", "digital cash", "double spend", "cut-and-choose", "blind signature", "identity splitting"]
---

In **1982–1988**, David Chaum invented **anonymous offline digital cash** with a jaw-dropping property:

> **Spend a coin ONCE** $\implies$ **Mathematically untraceable** (even the Bank cannot tell who spent it!).  
> **Spend the same coin TWICE** $\implies$ **Your real name/account ID pops straight out!**

### How double-spend identity splitting works!

Suppose Alice's bank account ID is **`I`** (e.g., `I = 4209`). When withdrawing a coin with serial number `S`:

1. Alice picks a **secret random slope $r$**, defining a secret **line**:
   $$L(x) = I + r \cdot x \pmod p$$
2. Inside the **blinded coin envelope**, Alice commits to `L` (Wait: in full Chaum–Fiat–Naor offline e-cash, she embeds $k$ pairs `(H(x_i), H(I ^ x_i))` verified by **cut-and-choose** when the Bank blindly signs the coin!).
3. **Spending ONCE at Bob's shop:** Bob picks a **random non-zero challenge $x_1$** and demands Alice evaluate **$y_1 = L(x_1) = I + r x_1$**.
   - One point `(x_1, y_1)` reveals **ZERO bits about `I`** (since `r` is a random one-time pad!)!
4. **Spending the SAME coin TWICE at Carol's shop:** Carol picks a **fresh random challenge $x_2 \neq x_1$** and gets **$y_2 = L(x_2) = I + r x_2$**!
5. When both shops deposit the coin at the Bank, the Bank spots the **duplicate serial number `S`**—and **solves two points for the y-intercept**:
   $$I = y_1 - x_1 \cdot \frac{y_2 - y_1}{x_2 - x_1} \pmod p!$$
   **Alice's exact identity is exposed immediately—with cryptographic proof!** *(And if a dishonest merchant replays Alice's transcript twice, $x_1 = x_2$ fails to expose Alice, protecting her from framing!)*

### Working Chaumian Double-Spend Identity Recovery in Python

```python
# For learning only: demonstrates Chaumian offline e-cash double-spend detection!
import secrets

p = 1000000007
alice_id = 42091984            # Alice's bank account ID
r = secrets.randbelow(p)       # Fresh random slope per coin!

def eval_coin_line(x):
    return (alice_id + r * x) % p

# 1. Alice spends coin once at Bob's shop (challenge x1)
x1 = secrets.randbelow(p - 1) + 1
y1 = eval_coin_line(x1)
print(f"After 1 spend (x1={x1}, y1={y1}): Bank learns ZERO about alice_id!")

# 2. Greedy Alice double-spends the SAME coin at Carol's shop (challenge x2 != x1)
x2 = secrets.randbelow(p - 1) + 1
while x2 == x1:
    x2 = secrets.randbelow(p - 1) + 1
y2 = eval_coin_line(x2)

# 3. Bank detects duplicate serial S and computes y-intercept = alice_id!
slope = ((y2 - y1) * pow((x2 - x1) % p, -1, p)) % p
recovered_id = (y1 - slope * x1) % p
print(f"DOUBLE SPEND DETECTED! Recovered ID = {recovered_id} (true = {alice_id})")
```

```output
After 1 spend (x1=..., y1=...): Bank learns ZERO about alice_id!
DOUBLE SPEND DETECTED! Recovered ID = 42091984 (true = 42091984)
```

### Check yourself

<details class="answer">
<summary>In Chaumian offline e-cash, why does spending a coin once hide Alice's identity while spending it twice reveals it?</summary>

Alice's identity $I$ is hidden as the **y-intercept** of a random linear function $L(x) = I + r x \bmod p$ (equivalently, XOR-split pairs). One merchant receives **one point** (information-theoretically hiding $I$), while double-spending gives the bank **two distinct points**—uniquely pinning down the line and recovering $I$!
</details>

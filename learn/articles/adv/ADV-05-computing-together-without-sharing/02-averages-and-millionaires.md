---
id: ADV-05.02
title: "Averages, Millionaires and naive-protocol failures"
level: L5
hard: false
prereqs: []
cues: ["Millionaires problem", "average salary", "collusion", "ring protocol", "semi-honest"]
---

### Naive Average Salary (and how two colluders break it!)

Suppose Alice, Bob, Carol, and Dave want their **average salary** without telling each other:
1. Alice picks huge random mask $R$, sends **$R + s_A$** to Bob.
2. Bob adds $s_B$, sends $R + s_A + s_B$ to Carol.
3. Carol adds $s_C$, sends to Dave.
4. Dave adds $s_D$, sends back to Alice.
5. Alice subtracts $R$ and divides by 4!

**Fatal flaw:** If **Bob and Dave collude**, they simply subtract Dave's incoming value from Bob's incoming value and learn **Carol's exact salary**: $(R + s_A + s_B + s_C) - (R + s_A + s_B) = s_C$! *(Additive secret sharing over all $n$ parties fixes single-pair collusion—only all $n - 1$ colluders together learn the last person's input!)*

### Yao's Millionaires' Problem (1982)
Two millionaires want to know **`x > y`?** without revealing $x$ or $y$! That single puzzle birthed the entire field of **Secure Multiparty Computation**—solved generally by **Yao's Garbled Circuits**!

### Fixing the salary average with additive secret sharing

Instead of passing running totals in a ring, each of the $n = 4$ employees splits their salary $s_i$ into **4 additive shares** modulo a huge prime $M$ (chosen larger than the maximum possible total payroll so nothing wraps around!):

$$s_i \equiv s_{i,1} + s_{i,2} + s_{i,3} + s_{i,4} \pmod M$$

1. Each employee keeps their own share $s_{i,i}$ and privately sends $s_{i,j}$ to employee $j$ (over TLS).
2. Each employee $j$ sums the 4 shares they hold: $t_j = \sum_{i=1}^4 s_{i,j} \bmod M$.
3. Everyone publishes only $t_j$. Summing $\sum t_j \bmod M = \sum s_i$ reveals the **exact sum** (divide by 4 for the average)!

**Security comparison (collusion resistance):**

| Protocol | 1 curious party learns? | 2 colluding parties learn? | $n - 1$ colluding parties learn? |
|---|---|---|---|
| **Ring offset** | Nothing (if non-Alice) | **Exact salary of trapped neighbor!** | Everything |
| **Additive secret sharing** | Nothing (uniform mod $M$) | **Only partial sum?** No—uniform noise! | Last honest party's salary (unavoidable: total − known sum!) |

*(Even with zero collusion in the protocol, **output leakage** still applies: if there are only 2 parties, knowing the average $A$ and your own salary $s_1$ trivially reveals $s_2 = 2A - s_1$!)*

### Working 4-party additive secret sharing sum in Python

```python
# For learning only: 4-party additive secret sharing average (collusion-resistant up to n-2).
import secrets

M = 1_000_000_007  # >> max sum of salaries
salaries = {"Alice": 120_000, "Bob": 95_000, "Carol": 140_000, "Dave": 105_000}
names = list(salaries.keys())

# Step 1: Each person splits their salary into 4 shares mod M
shares = {name: [] for name in names}
for s in salaries.values():
    parts = [secrets.randbelow(M) for _ in range(3)]
    parts.append((s - sum(parts)) % M)
    for recipient, part in zip(names, parts):
        shares[recipient].append(part)

# Step 2: Each person locally sums received shares
partials = [sum(shares[name]) % M for name in names]

# Step 3: Sum partials mod M and divide by 4
total = sum(partials) % M
print("Exact sum:", total, "| Average:", total / len(names))
print("Expected: ", sum(salaries.values()))
```

```output
Exact sum: 460000 | Average: 115000.0
Expected:  460000
```

### Semi-honest vs malicious adversaries

The protocol above is **semi-honest** (honest-but-curious): participants follow the rules while peeking at transcripts. A **malicious** Bob could report a bogus `s_Bob = 999_999_999` or alter his published partial sum $t_B$ to corrupt the average. Defending against malicious inputs requires **range/validity zero-knowledge proofs** (proving $s_i \in [0, 10^6]$) and **commitments/MACs** (as in **SPDZ**)!

### Check yourself

<details class="answer">
<summary>In the 4-person random-offset ring protocol for averaging salaries, what happens if Bob and Dave compare notes?</summary>

They subtract Bob's outgoing total ($R + s_A + s_B$) from Carol's outgoing total ($R + s_A + s_B + s_C$) to recover **Carol's exact salary** $s_C$ immediately!
</details>

<details class="answer">
<summary>Why is additive secret sharing immune to Bob and Dave colluding in a 4-party average?</summary>

Every individual salary is split across all 4 parties with fresh uniform randomness mod $M$. Even if Bob and Dave combine all shares they received, Carol's shares held by Alice and Carol herself remain unknown—so Carol's salary stays perfectly hidden (except for the unavoidable sum Alice + Carol implied by the public average).
</details>

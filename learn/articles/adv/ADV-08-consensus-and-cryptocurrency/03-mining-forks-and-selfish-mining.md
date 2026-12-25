---
id: ADV-08.03
title: "Mining, forks, 51% attacks and selfish mining"
level: L5
hard: false
prereqs: []
cues: ["Proof of Work", "Nakamoto consensus", "longest chain", "51% attack", "selfish mining", "orphan block", "confirmations"]
---

### Proof of Work (Nakamoto Consensus, 2008)

To solve **Sybil resistance** without a central gatekeeper ("1 IP ≠ 1 vote!"), miners repeatedly hash a block header + random `nonce` until:

$$\text{SHA-256}\bigl(\text{SHA-256}(\text{header} \parallel \text{nonce})\bigr) < \text{Target}$$

- **Difficulty adjustment:** Every 2,016 blocks (~2 weeks), Bitcoin rescales `Target` to keep average block time near **10 minutes**!
- **Fork resolution (longest / heaviest-work chain rule):** If two miners find valid blocks simultaneously, nodes follow whichever chain holds the **most cumulative Proof-of-Work**.
- **Confirmations:** Every new block buried atop your transaction makes rewriting history **exponentially harder** (classic **Nakamoto Gambler's Ruin** formula: for attacker hash share $q < 0.5$, catching up across $z$ confirmations drops exponentially with $z$!).

### Attacks on PoW chains

1. **51% Attack (majority hash power):** An attacker with $> 50\%$ hash rate can privately mine a **longer alternate chain**, then release it to **reverse their own recent payments (double-spend)** and **censor transactions**! *(They still **cannot** forge valid signatures or steal other people's coins!)*
2. **Selfish Mining (Eyal & Sirer, 2013):** Even an attacker with **$< 50\%$ hash power** (as low as **25%–33%** depending on network connectivity!) can **withhold newly mined blocks privately**, releasing them only right as honest miners catch up—wasting honest work and earning an **unfairly large share of block rewards**!

### Simulating a toy Proof-of-Work hash lottery in Python

```python
import hashlib

def mine(prev_hash: str, data: str, difficulty_zeros: int):
    prefix = "0" * difficulty_zeros
    nonce = 0
    while True:
        candidate = f"{prev_hash}|{data}|{nonce}".encode()
        h = hashlib.sha256(candidate).hexdigest()
        if h.startswith(prefix):
            return nonce, h
        nonce += 1

nonce, blk_hash = mine("0000abcd", "Alice->Bob:5", difficulty_zeros=4)
print(f"Mined block at nonce={nonce}: {blk_hash}")
```

```output
Mined block at nonce=...: 0000...
```

### Worked probability: Nakamoto's Gambler's Ruin catch-up odds

Suppose a merchant waits for **$z$ confirmations** before shipping an expensive item, and an attacker controls fraction $q < 0.5$ of global hash power (so honest miners control $p = 1 - q$). Using Nakamoto's classic catch-up approximation (Poisson arrival of attacker blocks while honest miners build $z$ blocks):

| Attacker hash share $q$ | $z = 1$ conf | $z = 3$ confs | $z = 6$ confs | $z = 10$ confs |
|---|---|---|---|---|
| **10%** (`0.10`) | 20.5% | 1.3% | **0.024%** | 0.0001% |
| **30%** (`0.30`) | 60.4% | 34.4% | **17.7%** | 7.6% |
| **40%** (`0.40`) | 82.0% | 65.7% | **50.3%** | 36.2% |

*(Exact values depend slightly on whether you count the attacker's pre-mined confirmation block, as in Bitcoin's whitepaper formula $1 - \sum_{k=0}^{z} \frac{\lambda^k e^{-\lambda}}{k!}\bigl(1 - (q/p)^{z-k}\bigr)$ with $\lambda = z q / p$.)* Notice the sobering lesson: **"6 confirmations"** gives ironclad comfort against a **10%** attacker, yet offers weak protection against a well-funded **30–40%** hash-rate attacker!

### Why selfish mining works even at $q = 1/3$

In selfish mining, suppose the attacker mines a block privately (lead = 1). Instead of publishing it immediately:
- If the attacker mines **another** block (lead = 2), whenever honest miners finally find 1 block, the attacker dumps **both** private blocks at once—instantly wiping out the honest miner's reward!
- If honest miners find 1 block while the attacker's lead is 1, the attacker publishes their withheld block immediately to trigger a **50/50 tie race** (where network fraction $\gamma$ of honest miners accidentally mine atop the attacker's block!).
- Even at $\gamma = 0$ (attacker loses *every* tie race), selfish mining beats honest mining for all $q > 1/3$! If the attacker enjoys strong network peering ($\gamma \to 1$), the threshold drops all the way to **$q > 0$** (theoretically profitable even for tiny fast-peering miners!).

### Check yourself

<details class="answer">
<summary>What CAN a 51% attacker do on Bitcoin, and what can they NOT do?</summary>

They **can** reverse their own recent transactions (double-spend), reorder blocks, and censor transactions. They **cannot** forge someone else's digital signature, steal coins from arbitrary wallets, or break the 21-million coin issuance rule enforced by honest full nodes!
</details>

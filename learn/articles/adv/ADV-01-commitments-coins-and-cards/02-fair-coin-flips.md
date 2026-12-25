---
id: ADV-01.02
title: "Fair coin flips over the telephone (Blum)"
level: L4
hard: false
prereqs: []
cues: ["Blum coin flip", "coin flipping by telephone", "commit-reveal", "abort attack", "Cleve impossibility"]
---

How can Alice and Bob flip a **fair coin** over a chat app when neither trusts the other? If Alice simply flips and shouts *"Heads!"*, she can lie.

### Protocol: Commit–Reveal Coin Flip (Manuel Blum, 1983)

1. **Alice** picks random bit $a \in \{0, 1\}$ and random nonce $r$, and sends **commitment** $C = \text{Com}(a, r)$.
2. **Bob** picks random bit $b \in \{0, 1\}$ and sends $b$ in the clear.
3. **Alice** opens `(a, r)`. Bob verifies $C$.
4. **Result:** $a \oplus b$!

**Why neither can bias the result:**
- Bob picks $b$ **before** knowing $a$ (hiding!) → $a \oplus b$ is 50/50 regardless of $b$.
- Alice locked in $a$ **before** knowing $b$ (binding!) → she cannot change $a$ after seeing $b$.

### The subtle trap: the abort attack!
Wait—in Step 3, Alice learns $b$ **first** and knows whether $a \oplus b$ means she **loses**! If Alice is a sore loser, she can simply **hang up ("abort")** and demand a re-flip! **Richard Cleve (1986)** proved this is **mathematically unavoidable** in any two-party coin flip without a trusted third party or financial penalty (which is why blockchain lotteries slash Alice's collateral deposit if she refuses to reveal!).

*(Blum's original 1983 variant also used **Blum integers $N = pq$** with $p \equiv q \equiv 3 \pmod 4$ and flipping "into a well": Alice sends $x = y^2 \bmod N$, Bob guesses the Jacobi sign of the square root $y$ that Alice chose, and Alice proves her choice by revealing $y$—or both roots if she reveals the flip, which exposes a non-trivial factor of $N$ via $\gcd(y_1 - y_2, N)$. Even this algebraic version remains vulnerable to an abort if Alice refuses to reveal the second half after seeing Bob's guess.)*

### Worked analysis: quantifying the abort bias

Suppose Alice wants Heads (`a ^ b = 1`) and aborts whenever she sees that the flip would yield Tails (`a ^ b = 0`), with no penalty applied. Assume a protocol allows at most one silent abort before defaulting to a re-flip:

| Strategy | P(Alice wins) | P(Bob wins) | P(Abort / retry) | Effective win rate after retries |
|---|---|---|---|---|
| Honest Alice, honest Bob | 0.50 | 0.50 | 0.00 | **50.0% / 50.0%** |
| Alice aborts once on loss | 0.50 | 0.00 | 0.50 | On retry: **75.0% / 25.0%** |
| Alice aborts up to $k$ times | $1 - 2^{-(k+1)}$ | $2^{-(k+1)}$ | — | Converges rapidly to **100%** |

That simple calculation explains **Cleve's impossibility theorem (1986)** intuitively: in *any* $r$-round two-party coin-flip protocol without an honest majority or enforceable penalty, a cheating party can bias the output by at least $\Omega(1/r)$ simply by aborting at the exact round where their conditional win probability crosses above `0.5`.

### How real systems defend against aborts

- **Collateral slashing (blockchain lotteries & games):** Both Alice and Bob lock a deposit $D$ larger than the pot $P$ before sending commitments. If Alice fails to open `(a, r)` before block height $t + \Delta$, the smart contract automatically sends Alice's deposit to Bob.
- **Publicly verifiable randomness beacons (`drand`, threshold BLS):** Instead of two mutually distrusting players, $n$ threshold nodes jointly compute a unique deterministic signature (a **VRF** or threshold BLS signature) on round number `t`. Because the signature is unique, *no single node* can choose whether to reveal or grind alternate outputs.
- **Common failure mode — short or predictable nonce:** If Alice commits with `SHA-256(str(a))` (forgetting the 256-bit random salt `r`), Bob trivially computes `SHA-256("0")` and `SHA-256("1")`, reads `a` immediately, and picks `b = a` (or `b = 1 - a`) to win **100%** of the time!

### Simulating a fair coin flip in Python

```python
import hashlib, secrets

def commit(bit: int):
    r = secrets.token_bytes(32)
    c = hashlib.sha256(bytes([bit]) + r).hexdigest()
    return c, r

# Step 1: Alice commits to random bit a
a = secrets.randbelow(2)
c_alice, r_alice = commit(a)

# Step 2: Bob sends random bit b in the clear
b = secrets.randbelow(2)

# Step 3: Alice opens (a, r_alice); Bob verifies commitment
verified = hashlib.sha256(bytes([a]) + r_alice).hexdigest() == c_alice
coin = a ^ b
print(f"Commitment verified: {verified} | Alice={a}, Bob={b} => Coin={coin} ({'Heads' if coin else 'Tails'})")
```

```output
Commitment verified: True | Alice=1, Bob=0 => Coin=1 (Heads)
```

### Check yourself

<details class="answer">
<summary>In commit-reveal coin flipping, how can Alice still bias the outcome if there is no penalty for aborting?</summary>

When Bob sends $b$ in Step 2, Alice immediately knows whether $a \oplus b$ wins or loses for her. She can **refuse to reveal** (aborting the protocol) whenever she loses, forcing a retry or denial of service—a flaw shown unavoidable by Cleve's theorem without penalties or a trusted arbiter.
</details>

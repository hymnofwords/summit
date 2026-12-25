---
id: ADV-02.05
title: "Fair key escrow and failsafe cryptography"
level: L6
hard: false
prereqs: []
cues: ["fair escrow", "verifiable escrow", "trustees", "split key", "Micali", "failsafe Diffie-Hellman"]
---

Remember the Clipper chip's political flaw in [[CRY-08.02]]? Cryptographers like Silvio Micali (1992) asked: *if escrow is ever used in a system, can you at least **mathematically prove** each trustee holds a **valid share** of the user's real key—without revealing the key to any single trustee?*

- **Fair public-key escrow (Micali):** Split private key $x = \sum x_i$ across $n$ trustees using **Feldman/Pedersen VSS**! Each trustee checks their share $x_i$ against public commitments $g^{x_i}$ (so Alice cannot send garbage to trustees while publishing $Y = \prod g^{x_i}$!).
- **Failsafe / Threshold decryption:** Even better for enterprise KMS backups—encrypt the escrow blob directly to a **$k$-of-$n$ trustee public key** with a **zero-knowledge proof** that the encrypted key matches the user's registered public key!

### Step-by-step: Micali's fair Diffie–Hellman escrow

Suppose Alice generates a private key $x \in \mathbb{Z}_q$ and publishes $Y = g^x \bmod p$, and there are $n = 3$ trustees:

1. **Additive split:** Alice draws random $x_1, x_2 \in \mathbb{Z}_q$ and sets $x_3 = (x - x_1 - x_2) \bmod q$, so $x_1 + x_2 + x_3 \equiv x \pmod q$.
2. **Public commitments:** Alice publishes $(Y_1, Y_2, Y_3) = (g^{x_1}, g^{x_2}, g^{x_3})$.
3. **Private delivery:** Alice encrypts each $x_i$ to trustee $i$'s public key (plus proof of encryption correctness).
4. **Independent verification:**
   - Each trustee $i$ checks $g^{x_i} \stackrel{?}{=} Y_i$ (verifying **their own** piece without seeing any other share!).
   - *Anyone* (a regulator, enterprise auditor, or CA) checks the single public product:
     $$Y_1 \cdot Y_2 \cdot Y_3 = g^{x_1 + x_2 + x_3} \stackrel{?}{=} Y!$$
5. **Cheat-proofness:** If Alice tries to send garbage $x_1'$ to Trustee 1, either $g^{x_1'} \neq Y_1$ (Trustee 1 rejects immediately!) or Alice altered $Y_1$ so $Y_1 Y_2 Y_3 \neq Y$ (the auditor rejects immediately!).

### Toy verification of Micali fair escrow in Python

```python
# For learning only: verifies split-key escrow shares match Y = g^x without assembling x.
import secrets

p, q, g = 1019, 509, 4
x = 277  # Alice's real private key
Y = pow(g, x, p)

x1, x2 = secrets.randbelow(q), secrets.randbelow(q)
x3 = (x - x1 - x2) % q
Y1, Y2, Y3 = pow(g, x1, p), pow(g, x2, p), pow(g, x3, p)

# Each trustee checks only their own share; auditor checks product == Y
t_ok = (pow(g, x1, p) == Y1) and (pow(g, x2, p) == Y2) and (pow(g, x3, p) == Y3)
auditor_ok = (Y1 * Y2 * Y3) % p == Y
print("Trustees verified shares:", t_ok, "| Auditor verified product:", auditor_ok)
print("Decoy share rejected:   ", pow(g, (x1 + 1) % q, p) == Y1)
```

```output
Trustees verified shares: True | Auditor verified product: True
Decoy share rejected:    False
```

### Real-world nuance: why fair escrow stays controversial

| Aspect | Unverifiable escrow (Clipper) | Fair / verifiable escrow (Micali / VSS) |
|---|---|---|
| User submits bogus share? | Possible without revealing key | **Blocked mathematically** |
| Single trustee steals key? | Prevented if split | Prevented ($k$-of-$n$ required) |
| Collusion of $k$ trustees? | **Breaks privacy** | **Breaks privacy** (math cannot prevent) |
| Operational breach / subpoena? | High systemic target | High systemic target |
| Enterprise recovery use case | Weak | Useful for **opt-in** corporate backups |

*(Remember the policy lesson from [[CRY-08.02]]: verifiable math guarantees **trustees hold valid shares**—it still cannot eliminate the operational risk of collusion, subpoenas, or breaches of the trustee pool itself! For voluntary enterprise key recovery—like recovering a departing employee's disk encryption key—threshold escrow works well because the organization itself owns both policy and risk. For mandatory government backdoors, the global attack surface remains unacceptable.)*

### Check yourself

<details class="answer">
<summary>What problem does Feldman/Pedersen VSS solve inside a "fair escrow" scheme?</summary>

It lets each trustee **verify their share corresponds to the user's actual public key** without assembling the full private key or letting the user submit bogus decoy shares.
</details>

<details class="answer">
<summary>Why does fair key escrow still fail to eliminate the main security risk highlighted during the Clipper chip debate?</summary>

Because cryptographic verifiability ensures trustees hold *valid* shares, not that they stay honest or uncompromised—any attacker, insider, or subpoena controlling a quorum of $k$ trustees still recovers the user's entire private key.
</details>

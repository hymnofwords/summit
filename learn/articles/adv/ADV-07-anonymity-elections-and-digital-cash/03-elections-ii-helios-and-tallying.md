---
id: ADV-07.03
title: "Elections II: Helios, homomorphic tallying and coercion resistance"
level: L6
hard: true
prereqs: []
cues: ["Helios", "Belenios", "homomorphic tallying", "Benaloh challenge", "E2E verifiable", "coercion resistance", "JCJ", "Civitas"]
---

Modern **End-to-End (`E2E`) verifiable** systems like **Helios** (used by **IACR** elections, universities, and nonprofits!) and **Belenios** let **everybody verify the entire count** mathematically **without trusting the server software**!

### How Helios works (4 elegant steps!)

1. **Threshold Key Setup:** $n$ independent trustees generate one **joint exponential ElGamal public key** $Y$ via DKG (threshold $t$-of-$n$ needed to decrypt—no single trustee can peek at individual ballots!).
2. **Encrypted Ballot + ZK OR-Proof:** Voter's browser encrypts vote $v \in \{0, 1\}$ as $E(g^v) = (g^r, g^v Y^r)$, and attaches a **CDS zero-knowledge OR-proof** (see [[ADV-03.04]]!) proving **$v = 0$ OR $v = 1$** (preventing a cheater from encrypting `v = 9999`!).
   - **Cast-or-Audit (Benaloh Challenge):** Before casting, the voter may challenge their browser to **spoil** the ballot and reveal randomness $r$—letting an independent app verify the browser wasn't silently changing the vote!
3. **Public Bulletin Board & Homomorphic Tally:** Everyone multiplies all valid encrypted ballots together:
   $$C_{\text{total}} = \prod_{i} E(g^{v_i}) = E\bigl(g^{\sum v_i}\bigr)$$
4. **Verifiable Threshold Decryption:** Trustees jointly decrypt **only $C_{\text{total}}$** (attaching Chaum–Pedersen DLEQ proofs!) and announce the final count $\sum v_i$—**no individual ballot is ever decrypted!**

### Worked mini-tally in Python: exponential ElGamal homomorphic count

Notice why Helios puts the vote in the **exponent** ($g^v$) rather than multiplying $v$ directly: multiplying ciphertexts adds exponents! Because the total YES count $T = \sum v_i$ is small (say, at most a few thousand or million), trustees recover $T$ from $g^T \bmod p$ via a tiny loop (or baby-step giant-step)—whereas trying to decrypt an individual vote stays completely protected by threshold decryption!

```python
# For learning only: tiny exponential ElGamal homomorphic election tally (no ZK proof shown).
import secrets

p, q, g = 1019, 509, 4
sk = 137  # In real Helios, split across t-of-n trustees via DKG!
Y = pow(g, sk, p)

def enc_vote(v: int):
    r = secrets.randbelow(q)
    return (pow(g, r, p), (pow(g, v, p) * pow(Y, r, p)) % p)

ballots = [enc_vote(v) for v in [1, 0, 1, 1, 0, 1, 0, 1]]  # 5 YES, 3 NO

# Public bulletin board multiplies all (c1, c2) pairs componentwise
C1, C2 = 1, 1
for c1, c2 in ballots:
    C1 = (C1 * c1) % p
    C2 = (C2 * c2) % p

# Trustees decrypt ONLY the aggregate (C1, C2) -> g^(sum v)
g_sum = (C2 * pow(pow(C1, sk, p), -1, p)) % p
tally = next(t for t in range(len(ballots) + 1) if pow(g, t, p) == g_sum)
print(f"Decrypted YES tally: {tally} out of {len(ballots)} ballots")
```

```output
Decrypted YES tally: 5 out of 8 ballots
```

*(Note the subtle **ballot-stuffing fix in Belenios**: Helios relies on the server authenticating voters by password/login, meaning a rogue server could technically stuff ballots for non-voters! **Belenios** closes that gap by giving each voter a separate signing credential issued by an independent Registrar, so universal verifiers check **both** eligibility and encryption proofs publicly!)*

### Why national internet elections remain disputed
- **Coercion & vote buying:** In Helios, if a voter saves their encryption randomness $r$, they can **prove** how they voted! (Protocols like **JCJ / Civitas** achieve coercion resistance using **fake credentials**, though they remain too complex for mass public use.)
- **Endpoint malware:** If a voter's laptop is infected, malware changes the vote *before* encryption (Benaloh audits help only statistically!).
- **Verdict:** **Helios/Belenios** are awesome for **low-coercion** club/association elections; for **high-stakes national elections**, cryptographers overwhelmingly still recommend **hand-marked paper ballots + risk-limiting audits**!

### Check yourself

<details class="answer">
<summary>Why MUST every voter attach a zero-knowledge OR-proof in a homomorphic tallying election like Helios?</summary>

Because ballots are never decrypted individually! Without a ZK proof that each ciphertext encodes strictly `0` or `1`, a malicious voter could encrypt `100000` (or `-500`) and silently hijack the entire election sum!
</details>

<details class="answer">
<summary>How does a "Benaloh challenge" (cast-or-audit) detect a hacked voting client?</summary>

The voter generates an encrypted ballot and *randomly* chooses either to **cast** it OR to **audit (spoil)** it—forcing the client to reveal the randomness `r` so a separate device verifies the ballot really matched the voter's selection. A cheating client cannot predict which ballots will be audited!
</details>

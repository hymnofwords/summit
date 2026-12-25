---
id: ADV-01.03
title: "Mental poker (SRA commutative encryption)"
level: L6
hard: false
prereqs: []
cues: ["mental poker", "SRA", "commutative encryption", "Legendre symbol", "card dealing"]
---

Can Alice and Bob deal a **shuffled deck of poker cards** online with **no central server**? Shamir, Rivest, and Adleman (**SRA**, 1979) proposed a beautiful solution using **commutative encryption** (where $E_A(E_B(x)) = E_B(E_A(x))$, such as Pohlig–Hellman $x \mapsto x^e \bmod p$!):

1. **Both shuffle & lock:** Alice encrypts all 52 cards with key $e_A$, shuffles, sends to Bob. Bob picks 5 cards for Alice (sending them back), encrypts the rest with $e_B$, shuffles, picks 5 for himself (asking Alice to unlock her layer!).
2. **Unlocking:** Alice strips $d_A$ from her own 5 cards—she sees **only** her hand! Bob strips $d_B$ from his own 5 cards!
3. **End of game:** Both reveal $(e_A, d_A)$ and $(e_B, d_B)$ to prove nobody cheated!

### The famous leak: quadratic residuosity!
Raw **SRA** (`c^e mod p`) has a **hilarious bug** pointed out by Lipton (1981): because $e_A$ and $e_B$ must be **odd** (coprime to $p - 1$), raising a card to an odd power **preserves its Legendre symbol** $\left(\frac{x}{p}\right)$!

$$\left(\frac{x^e}{p}\right) = \left(\frac{x}{p}\right)^e = \left(\frac{x}{p}\right)!$$

So Bob can tell instantly **which encrypted cards are squares vs non-squares mod $p$**—learning half the deck (e.g., **which cards are Aces!**) before the game even starts!

### Checking the SRA Legendre leak in Python

```python
# For learning only: proves raw SRA mental poker preserves quadratic residuosity!
p = 1009  # prime
def legendre(a, p):
    v = pow(a, (p - 1) // 2, p)
    return -1 if v == p - 1 else v

e_alice, e_bob = 57, 131  # odd exponents coprime to p - 1 = 1008
ace_card = 14             # Legendre(14, 1009) = +1 (quadratic residue)
two_card = 17             # Legendre(17, 1009) = -1 (non-residue)

for name, card in [("Ace (14)", ace_card), ("Two (17)", two_card)]:
    locked = pow(pow(card, e_alice, p), e_bob, p)
    print(f"{name}: original Legendre={legendre(card, p):+d}, double-encrypted Legendre={legendre(locked, p):+d}")
```

```output
Ace (14): original Legendre=+1, double-encrypted Legendre=+1
Two (17): original Legendre=-1, double-encrypted Legendre=-1
```

*(Modern mental poker fixes this using **ElGamal re-randomizable shuffle proofs** or **ZK proofs inside a prime-order subgroup** where all elements are quadratic residues!)*

### Why a single subgroup fixes the Legendre leak (and what still breaks)

Work inside a **safe-prime subgroup** $G$ of prime order $q$, where $p = 2q + 1$ and every card is encoded as a quadratic residue $m_i \in G$ (for example, $m_i = g^{k_i} \bmod p$ with distinct known exponents $k_i$). Now every single card has Legendre symbol `+1`, so raising to any exponent coprime to $q$ preserves `+1` uniformly and leaks **zero** parity bits!

However, naive **commutative Pohlig–Hellman** still faces two further subtle pitfalls:

1. **Product / subset relations:** In `x^e mod p`, multiplication is preserved! If card `A` is encoded as `2`, card `B` as `3`, and card `C` as `6`, then $E(A) \cdot E(B) \equiv E(C) \pmod p$ **even after double encryption**! Players must encode cards as **independent random generators** (or use **randomized ElGamal** $(g^r, m \cdot Y^r)$ where fresh randomness $r$ destroys multiplicative relations).
2. **Cheating during the shuffle:** Without a **zero-knowledge proof of shuffle** (such as Groth or Bayer–Groth), a malicious Alice can drop the Ace of Spades and replace it with a duplicate Two of Clubs—undetected until the end-of-game reveal!

### Comparing mental poker constructions

| Scheme | Commutative? | Legendre / product leak? | Verifiable mid-game shuffle? | Practical status |
|---|---|---|---|---|
| **Raw SRA** ($x^e \bmod p$) | Yes | **Broken** (leaks QR & products) | No (only end-of-game audit) | Classroom example only |
| **Safe-prime subgroup SRA** | Yes | QR fixed; product leak if naive encoding | No | Fragile |
| **Masking / re-encrypted ElGamal** | Yes (re-randomizable) | Eliminated (DDH) | Yes (with ZK shuffle proof) | **Modern standard** |

### Extra check: catching the naive card encoding leak

Suppose someone encodes a 3-card mini-deck inside `p = 1009` as `card = 4` (2²), `card = 9` (3²), and `card = 36` (6²). All three are quadratic residues (Legendre `+1`), yet for **any** secret exponents $e_A, e_B$:

$$E(4) \cdot E(9) \equiv (4 \cdot 9)^{e_A e_B} \equiv 36^{e_A e_B} \equiv E(36) \pmod p$$

Bob identifies the exact multiplicative triple among the locked cards without knowing $e_A$ or $e_B$!

### Check yourself

<details class="answer">
<summary>What card property leaks in naive SRA mental poker using odd exponents modulo a prime $p$?</summary>

The **Legendre symbol** (whether the card's numeric encoding is a quadratic residue mod $p$), because raising to any odd exponent leaves quadratic residuosity completely unchanged!
</details>

<details class="answer">
<summary>Even if all cards are encoded as quadratic residues, why can deterministic exponentiation $x^e \bmod p$ still leak which cards are in the deck?</summary>

Because $x \mapsto x^e \bmod p$ is **multiplicatively homomorphic**: if any card encoding equals the product of two other card encodings modulo $p$, their encrypted ciphertexts obey the exact same product relation!
</details>

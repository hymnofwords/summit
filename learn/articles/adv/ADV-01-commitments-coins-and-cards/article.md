## The 60-second version

How do two mutually distrustful strangers commit to a secret, flip a fair coin over the phone, deal poker cards with no dealer, or buy 1 secret out of 2 without telling the seller which? **Commitments** (`H(m || r)` or homomorphic **Pedersen** $g^m h^r$) act as sealed digital envelopes that are both **hiding** (nobody peeks) and **binding** (you cannot swap later). **Blum coin flipping** locks in a bit before the rival guesses, **SRA mental poker** uses commutative encryption, and **1-out-of-2 Oblivious Transfer (`OT`)** powers modern MPC!

## Use this when

- You need to lock in a choice *before* seeing an opponent's move (auctions, games, random beacons, ZK proofs).
- You need **homomorphic commitments** so verifiers can add committed numbers unseen (**Pedersen**).
- You are designing fair coin tosses, linked append-only timestamp logs, or **1-out-of-2 oblivious transfer**.

### A prediction in a sealed envelope

Before a match, you put your predicted score in a sealed envelope and give it to a friend. After the match you open it together. What does each person need from the envelope?

Your friend needs confidence that you could not replace the score later. You need confidence that your friend could not read it early. Those are binding and hiding. A commitment has a first step that fixes the choice and an opening step that lets someone check it. A physical envelope only illustrates the promises.

## When you're stuck on a problem like this

Check the classic **impossibility tradeoff** first:

1. **Commitments:** Can a scheme be *both* **perfectly hiding** AND **perfectly binding**? **NO!** Choose one:
   - **Hash commitment `H(m || r)`:** *Computationally* hiding + *computationally* binding (needs **randomness `r`**!).
   - **Pedersen `g^m h^r`:** **Information-theoretically (perfectly) hiding** + *computationally* binding (under DL!).
2. **Coin flips:** Watch for the **abort attack**—in two-party protocols, the party who learns the outcome *first* can unplug the modem if they lose (Cleve's impossibility!).
3. **Mental poker:** Naive commutative RSA/SRA **leaks quadratic residuosity** (high cards vs low cards!)—always check what algebraic invariant survives encryption!

<details class="answer">
<summary>Both players seal their choices. Has the game guaranteed that both will reveal them?</summary>

A commitment fixes what can be opened successfully. It cannot force someone to participate in the opening step. The rules of the game must also say what happens if a player walks away.
</details>

## Cheat card

| Tool | Construction | Core guarantee | Key pitfall |
|---|---|---|---|
| **Hash commitment** | $C = H(m \parallel r)$ (256-bit random $r$) | Hiding + binding (random oracle) | Omitting $r$ lets attackers brute-force small $m$! |
| **Pedersen commitment** | $C = g^m h^r \bmod p$ | **Perfectly hiding**, comp. binding, **additively homomorphic** | If creator knows $\log_g h$, binding breaks completely! |
| **Blum coin flip** | Commit $b$, rival guesses $b'$, output $b \oplus b'$ | Fair unless party aborts after seeing result | Use $n$-party commit-reveal + slashing/penalty for fairness |
| **Mental poker (SRA)** | Commutative $E_A(E_B(c))$ | Shuffle & lock cards with no dealer | Raw mod-$p$ power leaks **Legendre symbol** (card parity!) |
| **Linked timestamps** | $T_i = H(D_i \parallel T_{i-1})$ | Detects backdating/tampering (Haber–Stornetta) | Needs public witness (predecessor of blockchains!) |
| **1-of-2 Oblivious Transfer** | Sender sends $(m_0, m_1)$; receiver learns $m_b$ only | Sender doesn't learn $b$; receiver doesn't learn $m_{1-b}$ | Foundation of **garbled circuits & MPC** |

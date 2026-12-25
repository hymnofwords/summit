## The 60-second version

Storing a critical secret on one machine risks total loss; copying it to five machines multiplies theft risk. **Shamir's Secret Sharing (1979)** solves both using a degree-$(k-1)$ polynomial over a finite field $\mathbb{F}_p$ where $f(0) = s$: **any $k$ shares** reconstruct $s$ via **Lagrange interpolation**, while **$k - 1$ shares reveal ZERO information** (information-theoretic secrecy!). Add **Feldman** or **Pedersen Verifiable Secret Sharing (`VSS`)** to catch lying dealers or shareholders, **proactive refresh** to rotate shares periodically, and **DKG + threshold signing (`FROST`)** so the master key never exists in one place at all!

## Use this when

- You need **$k$-of-$n$ backup/recovery** for root keys, KMS master secrets, or cryptocurrency seed phrases (`SLIP-39`).
- A malicious dealer or shareholder might submit a **corrupted share** (**Feldman / Pedersen VSS**).
- You want **$k$ devices to sign together** without ever reassembling the private key (**DKG + FROST**).

### How many shares can go missing?

Five organisers hold shares of a recovery secret. Any three can restore it. One organiser travels abroad and another loses a device. Can the group still recover the secret?

Three shares remain, exactly the threshold. Losing one more would leave only two. In a perfect threshold scheme those two reveal no information about the secret by themselves. That is different from cutting a written password into pieces, where each person could already read part of it.

## When you're stuck on a problem like this

Watch out for the four classic secret-sharing pitfalls:

1. **Ordinary integer arithmetic instead of a finite field!** Sharing over $\mathbb{Z}$ or floats leaks range/rounding info! Always work in $\mathbb{F}_p$ (prime $p > s, n$) or $\text{GF}(2^8)$ byte-by-byte!
2. **Non-random coefficients!** Using small or predictable $a_1, \dots, a_{k-1}$ leaks the secret! Always draw from a CSPRNG (`secrets`).
3. **Unverified shares!** Standard Shamir silently reconstructs **garbage** if even 1 share is forged—always attach a checksum or **VSS commitments**!
4. **Reconstructing on a single computer!** The moment you join $k$ shares in RAM, that single computer becomes a single point of failure—use **threshold signing (`FROST`)** whenever possible!

<details class="answer">
<summary>One organiser makes two copies of the same share. Do they count as two shares towards the threshold?</summary>

No. They represent the same piece of information. A spare copy can improve availability for that organiser, but reconstruction depends on distinct shares. Count distinct share identifiers before counting files.
</details>

## Cheat card

| Scheme | Mechanism | Security | Key feature |
|---|---|---|---|
| **XOR ($n$-of-$n$)** | $s = s_1 \oplus \dots \oplus s_n$ | Information-theoretic | No fault tolerance (1 lost share = lost secret!) |
| **Shamir ($k$-of-$n$)** | Degree $k-1$ poly over $\mathbb{F}_p$ | **Information-theoretic** | Exact threshold; $k-1$ reveals 0 bits! |
| **Blakley ($k$-of-$n$)** | Intersect $k$ hyperplanes in $\mathbb{F}_p^k$ | Information-theoretic | Shares are $k\times$ larger than Shamir |
| **Asmuth–Bloom (CRT)** | Congruences mod coprime $m_i$ | Conditional / range | Based on Chinese Remainder Theorem |
| **Feldman VSS** | Public $g^{a_j}$ commitments | Comp. hiding, checks shares | Detects cheating dealer & fake shares! |
| **Pedersen VSS** | Public $g^{a_j} h^{b_j}$ commitments | **Perfectly hiding**, checks shares | Prevents even unbounded dealer-side leakage |
| **Proactive SS** | Add random degree-$(k-1)$ zero-poly ($f(0)=0$) | Resets attacker progress | Mobile adversary must steal $k$ shares *in one epoch* |
| **DKG + FROST** | Joint Pedersen VSS + threshold Schnorr | Key never exists anywhere! | Standardized in **`RFC 9591`** |

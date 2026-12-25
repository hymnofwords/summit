## The 60-second version

Encryption hides **what** you say, not **who** is talking. **David Chaum** invented three foundational privacy tools to hide metadata too: **mixnets** (and DC-nets, evolving into **Tor onion routing**), **end-to-end verifiable elections** (like **Helios**: homomorphic tallying + ZK validity proofs + Benaloh challenges), and **anonymous digital cash** (**blind signatures** + secret identity splitting so **spending once stays anonymous, while spending twice reveals your name!**). Today those exact ideas power **Privacy Pass** anonymous web tokens and low-stakes verifiable voting.

## Use this when

- You need to hide **sender/receiver metadata** (**DC-net**, **mixnet**, **Tor onion routing**).
- You are evaluating an **online voting system** against formal requirements (secrecy, eligibility, universal verifiability, **coercion resistance**!).
- You want to understand **Chaumian e-cash** double-spend detection or **Privacy Pass** (`RFC 9576`).

### One vote and a private choice

A classroom election needs to check that every voter is eligible, that nobody votes twice and that nobody can link a counted ballot to its author. Which of those jobs needs a name?

Checking the class register needs an identity. Counting the marks on a ballot does not. Picture a register at the door and an unmarked ballot box across the room. The challenge online is to preserve eligibility and prevent duplicate votes without leaving a trail that reconnects each choice to a voter.

## When you're stuck on a problem like this

Separate **privacy** from **integrity** from **coercion resistance**:

1. **Anonymity:** Did you strip **network timing/size/IP** metadata too? TLS alone never hides who connects to whom!
2. **E-voting paradox:** How do you prove *your* vote was counted (**individual verifiability**) **without** giving you a **receipt** you could sell to a vote buyer (**receipt-freeness / coercion resistance**)? That exact tension makes national internet elections fiercely disputed!
3. **Digital cash:** How do you stay anonymous on 1 spend yet catch a cheater on 2 spends? Embed **2 evaluations of a linear secret line $P(x) = \text{ID} + r x$**—1 point hides `ID`, **2 points expose `ID`**!

<details class="answer">
<summary>Why count issued ballots and counted ballots separately?</summary>

Some eligible voters may take a ballot and never cast it. Tracking separate totals helps explain a gap while keeping choices private. A reconciliation should account for unused or spoiled ballots under the election rules.
</details>

## Cheat card

| System | Core mechanism | What it protects | Main limit / threat |
|---|---|---|---|
| **DC-net** (Dining Cryptographers) | Pairwise XOR pads sum to `msg` | **Unconditional** sender anonymity | Collisions, disruption by 1 troll, $O(n^2)$ pads |
| **Mixnet** (Chaum, 1981) | Layered re-encryption + shuffle batch | Hides sender↔receiver link even from global observer (high latency!) | High latency; needs $\ge 1$ honest mix |
| **Onion routing (Tor)** | 3-hop layered encryption circuit | Low-latency web browsing anonymity | Vulnerable to **end-to-end traffic correlation**! |
| **Helios** (E2E verifiable voting) | Exponential ElGamal + ZK OR-proofs + threshold trustees | Individual + universal verifiability | **NOT coercion-resistant** (suited to clubs/IACR, not national elections!) |
| **Chaumian e-cash** | Blind RSA sig + ID-splitting line | Unlinkable offline payment; double-spend exposes cheater! | Requires bank to track spent serials; privacy friction |
| **Privacy Pass** (`RFC 9576`) | Blind RSA / VOPRF anonymous tokens | Unlinkable CAPTCHA bypass / rate limiting | Single-bit/bounded rate limits |

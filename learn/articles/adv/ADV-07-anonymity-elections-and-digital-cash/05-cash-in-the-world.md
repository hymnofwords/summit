---
id: ADV-07.05
title: "Cash in the world: Privacy Pass, e-cash history and CBDCs"
level: L4
hard: false
prereqs: []
cues: ["DigiCash", "Privacy Pass", "RFC 9576", "CBDC", "perfect crime", "unlinkable tokens"]
---

### Why DigiCash died—and where Chaumian tokens live today!
- **DigiCash (`eCash`, 1990s):** David Chaum's real-world company failed commercially in 1998—not because of broken math, but because **credit cards were already convenient** and merchants didn't want extra bank software. (Also famously noted: *blindly signed ransom*—the "perfect crime" paper by von Solms & Naccache!)
- **Privacy Pass (`RFC 9576`, 2024):** The modern triumph of blind signatures! Used across **Cloudflare, Apple Private Access Tokens, and Fastly** to verify *"you are a real human who passed a check"* via an **unlinkable anonymous token**—eliminating invasive tracking cookies and repetitive CAPTCHAs!
- **Digital cash today:** **Central Bank Digital Currencies (`CBDCs`)** and privacy-preserving payment research (such as GNU Taler—**merchant-transparent, buyer-anonymous** Chaumian cash!) actively balance **anti-money-laundering (`AML`)** auditability with strong payer privacy.

### Anatomy of Privacy Pass (`RFC 9576 / 9577 / 9578`)

Look at how clean the **three-role split** is in real-world Privacy Pass deployments (no user tracking across sites!):

1. **Client** visits an **Origin** site (e.g., behind a CDN) and receives a `WWW-Authenticate: PrivateToken` challenge header containing the origin's name and an issuer key ID.
2. **Client** proves humanity (or device integrity) to an **Attester** (for example, Apple iCloud verifying an enrolled device or a web CAPTCHA solved once), then sends a **blinded random token nonce** to the **Issuer**.
3. **Issuer** signs blindly (using `RFC 9474` **Blind RSA** for publicly verifiable tokens, or **VOPRF** for privately verifiable tokens) and returns the blind signature.
4. **Client** unblinds and redeems `(nonce, signature)` at the **Origin** later! The Origin verifies the signature **and** records the `nonce` as spent (preventing double-spending of one token!)—yet **neither the Issuer nor the Origin can correlate** which user received which token!

### Comparing electronic cash & token architectures

| System | Payer anonymous? | Payee transparent (tax/AML)? | Double-spend defense | Core crypto tool |
|---|---|---|---|---|
| **DigiCash (`eCash`, 1990s)** | Yes | Partially | Bank online serial-number database | Chaumian blind RSA |
| **Bitcoin (2009)** | Pseudonymous only | Public ledger | Decentralized PoW consensus | ECDSA / Schnorr + UTXOs |
| **GNU Taler (modern)** | **Yes** | **Yes** (auditable merchants!) | Exchange spent-coin DB | Blind RSA + refresh proofs |
| **Privacy Pass (`RFC 9576`)** | **Yes** | N/A (access token) | Origin nonce-redemption cache | Blind RSA (`RFC 9474`) / VOPRF |
| **Retail CBDC designs** | Tiered / capped | Yes (regulated KYC) | Central or DLT ledger | Varies (token vs account) |

### The "perfect crime" & regulatory design tradeoff

In 1992, Sebastiaan von Solms and David Naccache warned that *fully* anonymous, two-way untraceable cash lets a kidnapper receive blindly signed ransom notes: if the victim pays with blinded coins and later publishes the blinded blobs, the bank **cannot link** the withdrawn notes to the deposited ransom! That exact tension explains why modern designs like **GNU Taler** and **tiered CBDCs** make **payers anonymous** (preserving consumer privacy!) while keeping **merchants/recipients transparently identifiable** for taxation and anti-money-laundering enforcement.

### Check yourself

<details class="answer">
<summary>How does Privacy Pass (RFC 9576) protect user privacy while still fighting bots?</summary>

An attester verifies the user once and issues **blind-signed (or VOPRF) anonymous tokens**. When the user later redeems a token at an origin site, the origin verifies authenticity cryptographically **without being able to link** the redemption back to the user's identity or attestation event!
</details>

<details class="answer">
<summary>How does GNU Taler address the von Solms–Naccache "perfect crime" concern while keeping consumer purchases private?</summary>

It uses **asymmetric privacy**: buyers remain unlinkable and anonymous when spending coins, while **merchants must be identified** when redeeming coins back into bank deposits—preventing untraceable ransom payouts or tax evasion!
</details>

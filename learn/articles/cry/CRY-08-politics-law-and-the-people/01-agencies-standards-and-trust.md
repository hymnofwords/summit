---
id: CRY-08.01
title: "Agencies, standards and trust"
level: L1
hard: false
prereqs: []
cues: ["NIST", "NSA", "IETF", "ISO", "FIPS", "Dual_EC_DRBG", "open competition", "standards trust"]
---

Every time your browser opens a TLS connection, it relies on algorithms chosen by committees and agencies. Knowing **who** designs, evaluates, and publishes cryptographic standards explains both why modern systems are remarkably reliable and why trust failures like `Dual_EC_DRBG` caused lasting institutional reform.

![Cryptography policy and standards timeline from 1976 DH and DES through 1990s Crypto Wars and 2001 AES to 2024 NIST PQC standards](img/overview.svg)

> [!picture] Building codes versus secret blueprints
> A trustworthy cryptographic standard works like a public building code: engineers worldwide inspect the stress tables, try to break test beams, and agree on safety margins before a bridge opens. A closed specification asks drivers to trust the builder's word alone.

### Who sets the standards?

- **NIST (National Institute of Standards and Technology, US):** Publishes Federal Information Processing Standards (`FIPS`) and Special Publications (`SP 800-*`). After early friction around closed NSA designs, NIST adopted **open multi-year competitions** for AES (`FIPS 197`, 2001), SHA-3 (`FIPS 202`, 2015), lightweight cryptography (Ascon, 2023), and post-quantum cryptography (`FIPS 203/204/205`, August 2024).
- **NSA (National Security Agency, US):** Holds dual missions—signals intelligence (offense) and cybersecurity/information assurance (defense). Historically, NSA designed DES tweaks (strengthening S-boxes against differential cryptanalysis while keeping the 56-bit key short), Skipjack, SHA-1, and SHA-2, and runs the CSfC (Commercial Solutions for Classified) and CNSA 2.0 suites. Its National Computer Security Center (NCSC) published the 1980s "Rainbow Series" (e.g., the Orange Book for trusted systems).
- **IETF and CFRG:** The Internet Engineering Task Force standardizes protocols (TLS 1.3 `RFC 8446`, SSH, Noise-adjacent drafts, FROST `RFC 9591`) via rough consensus and running code. Its Crypto Forum Research Group (`CFRG`) reviews primitives like Curve25519/X25519 (`RFC 7748`), EdDSA (`RFC 8032`), and ChaCha20-Poly1305 (`RFC 8439`).
- **ISO/IEC JTC 1/SC 27:** International standards body publishing multi-vendor algorithms (such as Camellia, Whirlpool, PRESENT, and various signature schemes). ISO also standardizes Common Criteria (`ISO/IEC 15408`) security evaluation profiles.
- **European and national bodies:** ETSI (mobile/5G/quantum-safe specs), ENISA (EU cybersecurity agency), Germany's BSI, France's ANSSI, Japan's CRYPTREC, South Korea's KISA, and China's OSCCA (SM2/SM3/SM4).

### Lifecycle of a modern standard

```text
Open call & security goals
  -> Candidate submissions (public specs + reference code + known-answer tests)
  -> Multi-year public cryptanalysis (conferences, ePrint, breaking weak designs)
  -> Finalist selection & parameter tuning
  -> Draft standard + public comment period
  -> Final publication + validation program (e.g. FIPS 140-3, ACVP)
  -> Maintenance, deprecation, and withdrawal (e.g. 3DES withdrawn Jan 2024)
```

### When trust fails: the Dual_EC_DRBG case

`Dual_EC_DRBG` was a deterministic random bit generator standardized in `NIST SP 800-90A` (2006) and `ISO/IEC 18031`, based on an elliptic curve (`P-256`, `P-384`, or `P-521`) with two fixed points $P$ and $Q$. For each output block, it computed:

$$s_{i+1} = (s_i \cdot P)_x, \qquad r_i = (s_i \cdot Q)_x$$

and truncated the top 16 bits of $r_i$ to produce 240 bits of output.

At CRYPTO 2007, Dan Shumow and Niels Ferguson demonstrated a **kleptographic backdoor**: if whoever picked $P$ and $Q$ knew the secret scalar $d$ such that $P = d \cdot Q$ (so $Q = e \cdot P$ with $e = d^{-1} \bmod n$), then given a single 32-byte block of output (guessing the missing 16 top bits in at most $2^{16}$ tries), the trapdoor holder recovers $s_{i+1} \cdot P$ by multiplying the candidate curve point $R$ by $d$:

$$d \cdot R = d \cdot (s_i \cdot Q) = s_i \cdot (d \cdot Q) = s_i \cdot P$$

and predicts **every future output** of the generator.

In 2013, leaked documents reported that the NSA had pushed `Dual_EC_DRBG` into the standard as part of a covert program, and RSA Security had been paid \$10 million to make it the default in BSAFE. Later in 2015, the Juniper ScreenOS incident revealed an attacker had silently replaced the `Q` constant in production VPN firmware to redirect that trapdoor to themselves—vividly illustrating why backdoors cannot be restricted to one authorized user.

NIST issued a public advisory in September 2013 and **formally withdrew `Dual_EC_DRBG` in April 2014** (`SP 800-90A Rev. 1`). Its legacy is permanent: standards bodies now require **nothing-up-my-sleeve** constants (derived from digits of $\pi$, SHA hashes of ASCII strings, or small algebraic parameters like Curve25519's $A = 486662$) and open competition processes.

> [!watch] Validated does not always mean modern
> Certification programs like `FIPS 140-3` verify implementation conformance, RNG health checks, and boundary controls against approved lists. Because certification takes time, compliance mandates can lag behind cutting-edge consensus—check both the standard's *status* (active, legacy, deprecated, withdrawn) and its *cryptographic margin*.

### Worked comparison: tracing a standard from birth to retirement

| Standard | Origin | Design model | Key turning point | Status (2026) |
|---|---|---|---|---|
| **DES** (`FIPS 46`) | IBM Lucifer + NSA | Closed tweaks | 1998 EFF Deep Crack broke 56-bit key in 56 hours | Withdrawn (2005); 3DES withdrawn (2024) |
| **AES** (`FIPS 197`) | Rijndael (Belgium) | Open competition | Selected 2000 from 15 candidates | Active global default |
| **Dual_EC_DRBG** (`SP 800-90A`) | NSA-backed | Closed constants | Shumow–Ferguson (2007); Juniper (2015) | Withdrawn (2014) |
| **ML-KEM** (`FIPS 203`) | Kyber (EU/academic) | Open PQC competition | Finalized August 2024 | Active post-quantum default |

### Check yourself

<details class="answer">
<summary>What mathematical relation between P and Q enables the Dual_EC_DRBG backdoor?</summary>

Knowing the discrete logarithm $d$ such that $P = d \cdot Q$ (equivalently $e = d^{-1} \bmod n$ with $Q = e \cdot P$). From a single observed output, an attacker reconstructs the full curve point $R = s_i Q$ (testing up to $2^{16}$ missing top bits) and computes $d R = s_i P$, whose $x$-coordinate is the next internal state $s_{i+1}$.
</details>

<details class="answer">
<summary>Why do modern standards use "nothing-up-my-sleeve" constants?</summary>

Generating constants deterministically from public, rigid inputs (like the fractional bits of $\pi$ or a hash of an obvious string) proves the designer could not have secretly searched through millions of candidates to embed a trapdoor or weak structure.
</details>

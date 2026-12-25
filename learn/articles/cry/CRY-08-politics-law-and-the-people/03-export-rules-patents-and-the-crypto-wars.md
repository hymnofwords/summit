---
id: CRY-08.03
title: "Export rules, patents and the crypto wars"
level: L2
hard: false
prereqs: []
cues: ["Crypto Wars", "ITAR", "EAR", "Wassenaar", "Bernstein", "export control", "40-bit", "RSA patent", "Schnorr patent"]
---

During the 1990s, strong encryption software was legally classified in the United States as a **munition**—alongside tanks, missiles, and fighter jets. Exporting source code or a browser with 128-bit encryption could violate the Arms Export Control Act unless granted an export license. That collision between national security, free speech, commerce, and patent law shaped the entire internet.

### Export controls: ITAR, EAR, and Wassenaar

- **ITAR (International Traffic in Arms Regulations):** Administered by the US State Department, ITAR placed cryptographic hardware and software on the **United States Munitions List (USML)**. For years, general software exporters were restricted to crippled key lengths: **40-bit symmetric** (`RC2`, `RC4`, `DES-40`), **512-bit RSA** (`EXPORT_RSA`), and short Diffie–Hellman parameters. Those deliberate weaknesses later haunted TLS decades afterward as the **FREAK** (2015) and **Logjam** (2015) downgrade attacks!
- **Printed book loophole:** Ironically, exporting a *floppy disk* containing PGP source code triggered a federal investigation of Phil Zimmermann (1993–1996, dropped without indictment), while exporting a *printed book* containing the exact same source code in OCR-friendly font was protected under the First Amendment.
- **EAR (Export Administration Regulations):** In 1996, commercial encryption shifted from ITAR to the Commerce Department's Bureau of Industry and Security (`BIS`). Between 1996 and 2000, rules steadily loosened: mass-market software and publicly available open-source code became eligible for export with minimal notification rather than pre-approval licenses.
- ***Bernstein v. United States* (1999):** Cryptographer Daniel J. Bernstein sued for the right to publish his `Snuffle` cipher source code. The Ninth Circuit ruled that **source code is speech** protected by the First Amendment, accelerating the 2000 export-rule liberalization.
- **Wassenaar Arrangement (1996):** A multilateral export control regime involving 42 participating countries covering "dual-use" goods and technologies. Over time, Wassenaar carved out exemptions for mass-market cryptography and public-domain/open-source code, though nations still enforce differing import/use rules (historically France, Russia, China, and others restricted domestic civilian encryption or required licensing/registration).

> [!watch] Export-grade ciphers never truly disappeared overnight
> Even after the US loosened export rules in 2000, legacy 40-bit and 512-bit "export" suites remained compiled into OpenSSL and browsers for 15 more years. In 2015, **FREAK** forced clients to accept `512-bit` RSA keys and **Logjam** downgraded TLS to `512-bit` DH primes—demonstrating that intentional crypto weaknesses impose long-term ecosystem debt.

### Patents that froze adoption (and their expirations)

For two decades, patent portfolios dictated which algorithms engineers could legally deploy:

| Patent / Algorithm | Key holders | Filed / Granted | Expiration | Historical impact |
|---|---|---|---|---|
| **Diffie–Hellman–Merkle** | Stanford / Cylink / Public Key Partners (PKP) | 1976–1977 | **1997** | Slowed early open key-exchange deployment |
| **RSA** (`US 4,405,829`) | MIT / RSA Data Security | 1977 / 1983 | **September 2000** | Prompted free alternatives like DSA & GPG; OpenSSL/SSH shifted fast after expiry |
| **Schnorr signatures** (`US 4,995,082`) | Claus-Peter Schnorr | 1989 / 1991 | **February 2008** | One reason NIST standardized DSA (1991) instead of Schnorr; later revived in EdDSA, Taproot, FROST |
| **IDEA** | Ascom / MediaCrypt | 1991 | **2011–2012** | Used in early PGP; avoided by AES & general software until expiry |
| **Elliptic-curve optimizations** | Certicom | 1990s–2000s | Mostly expired (~2017–2020) | Slowed NIST P-curve adoption in free software; drove Bernstein's clean-room Curve25519 |

### A dated timeline (1970–2026)

```text
1976  Diffie & Hellman publish "New Directions in Cryptography"
1977  DES standardized (FIPS 46); RSA paper published (Rivest, Shamir, Adleman)
1991  Phil Zimmermann releases PGP 1.0; NIST proposes DSA (Schnorr patent workaround)
1993  Clipper chip (EES/Skipjack) announced; US DOJ investigates PGP export
1994  Matt Blaze breaks Clipper LEAF; Netscape releases SSL 1.0/2.0 (40-bit export)
1996  Encryption shifts from ITAR to EAR; IAB/IESG publish RFC 1984 opposing escrow
1998  EFF Deep Crack breaks 56-bit DES in 56 hours; NSA declassifies Skipjack
1999  Bernstein v. US holds source code is protected speech; US relaxes mass-market rules (2000)
2000  RSA patent expires (Sept 20); NIST selects Rijndael as AES (Oct)
2008  Schnorr patent expires; Bitcoin whitepaper published
2013  Snowden disclosures expose Dual_EC_DRBG & mass surveillance; TLS 1.3 & E2EE surge
2015  FREAK & Logjam kill remaining export suites; RFC 7568 bans RC4 in TLS
2024  NIST finalizes ML-KEM, ML-DSA, SLH-DSA (FIPS 203/204/205); 3DES withdrawn
2025  NIST selects HQC as backup PQC KEM; industry deploys hybrid X25519+ML-KEM-768
```

### Legal status of digital signatures

Courts and legislatures separated *authentication rules* from *secrecy rules* early. Laws such as the US **ESIGN Act** (2000), **UETA**, and the EU's **eIDAS** regulation (`910/2014`, updated by `eIDAS 2.0` in 2024) grant qualified electronic signatures legal equivalence to handwritten ink—*provided* identity binding, tamper resistance, and key custody meet statutory standards.

### Check yourself

<details class="answer">
<summary>Why did NIST standardize DSA in 1991 instead of Schnorr's simpler signature scheme?</summary>

Claus-Peter Schnorr held a US patent (`US 4,995,082`) covering his signature scheme until February 2008. NIST designed DSA to work around that patent—only for Schnorr signatures to dominate modern protocols (Ed25519, BIP-340, FROST) after the patent expired.
</details>

<details class="answer">
<summary>How did 1990s US export rules damage internet security 15 years later?</summary>

Export rules forced vendors to ship weak 40-bit symmetric and 512-bit RSA/DH "export" cipher suites. Legacy compatibility left those suites enabled on servers, enabling the 2015 **FREAK** and **Logjam** downgrade attacks against modern clients.
</details>

---
id: CRY-08.04
title: "The community"
level: L1
hard: false
prereqs: []
cues: ["IACR", "cypherpunks", "EFF", "Real World Crypto", "snake oil", "evaluating crypto claims", "Schneier", "open review"]
---

Cryptography relies on an adversarial, global community that takes pride in breaking weak claims politely and publicly. Knowing its institutions—and how to spot bad "snake oil" claims—helps you stay current without being misled by marketing hype.

### Notable organizations and gathering places

- **IACR (International Association for Cryptologic Research):** Founded in 1982. Hosts the flagship academic conferences—**CRYPTO** (Santa Barbara), **EUROCRYPT**, **ASIACRYPT**, **CHES** (hardware/side-channels), **FSE** (symmetric design), **TCC** (theory), and **PKC** (public key). Publishes the open-access **Cryptology ePrint Archive** where nearly every major break and construction first appears.
- **Real World Crypto (RWC):** Bridges academic proofs and deployed systems (TLS, Signal, WireGuard, HSMs, post-quantum migrations, privacy tools).
- **EFF (Electronic Frontier Foundation):** Digital civil-liberties nonprofit founded in 1990. Built the `Deep Crack` DES breaker in 1998 to prove 56-bit DES was obsolete, runs Let's Encrypt (via ISRG), and defends encryption rights in court.
- **The Cypherpunks (1992+):** A mailing list founded by Eric Hughes, Timothy C. May, and John Gilmore advocating privacy through working code ("cypherpunks write code"). Early contributors included Hal Finney, Adam Back, Wei Dai, Nick Szabo, Phil Zimmermann, and Julian Assange; ideas like Hashcash, anonymous remailers, and digital cash grew straight out of that list.
- **IETF mailing lists & CFRG:** Where engineers argue over exact byte layouts, domain separation, error handling, and test vectors before an RFC freezes.

### Influential people you will meet throughout this track

- **Whitfield Diffie, Martin Hellman & Ralph Merkle:** Invented public-key exchange and Merkle puzzles/trees (1976–1978).
- **Ron Rivest, Adi Shamir & Leonard Adleman:** Co-invented RSA (1977); Shamir also co-invented secret sharing, differential cryptanalysis (with Eli Biham), and ID-based cryptography.
- **Horst Feistel:** Designed Lucifer and the Feistel network behind DES.
- **Claude Shannon:** Founded information theory and proved the one-time pad achieves perfect secrecy (1949).
- **Joan Daemen & Vincent Rijmen:** Designed Rijndael/AES and (with Guido Bertoni and Gilles Van Assche) Keccak/SHA-3.
- **Daniel J. Bernstein:** Designed Salsa20, ChaCha20, Curve25519/Ed25519, Poly1305, and litigated *Bernstein v. US*.
- **Bruce Schneier:** Author of *Applied Cryptography*, co-designer of Blowfish/Twofish/Skein/Threefish, and prominent security communicator.
- **David Chaum:** Pioneered blind signatures, anonymous e-cash, mixnets, and verifiable voting.
- **Shafi Goldwasser & Silvio Micali:** Defined semantic security, probabilistic encryption, and (with Charles Rackoff) zero-knowledge proofs.
- **Taher Elgamal:** Invented ElGamal encryption/signatures and championed SSL as chief scientist at Netscape.

### How to judge an "unbreakable" product claim (snake-oil detector)

Whenever a vendor announces a revolutionary cipher, run this checklist:

| Red flag | Why it matters | Healthy alternative |
|---|---|---|
| "Proprietary / secret algorithm" | Violates **Kerckhoffs's principle**; hides trivial flaws from peer review | Public spec (AES-256-GCM, ChaCha20-Poly1305, ML-KEM) |
| "Military-grade 2048-bit symmetric encryption" | Confuses RSA key sizes with symmetric key sizes; buzzword marketing | Exact suite names (`TLS_AES_256_GCM_SHA384`, `X25519`) |
| "Unbreakable because it uses chaos / DNA / prime magic" | Confuses complexity or obscurity with cryptographic security proofs | Reduction to well-studied hard problems & years of cryptanalysis |
| "No key management / zero-trust quantum-proof patented math" | Ignores metadata, endpoints, side channels, and authentication | Clear threat model, third-party audit report, public test vectors |
| "Our team wrote our own TLS/encryption library" | Implementation bugs (nonce reuse, timing leaks, padding oracles) dominate real breaks | Audited, battle-tested libraries (`libsodium`, `BoringSSL`, `OpenSSL`, `rustls`) |

> [!story] The one-time pad sales pitch
> Every few years a startup announces "unbreakable quantum-proof encryption using a one-time pad." Ask one question: *how does your product securely distribute a truly random key as long as every video call, without reusing a single bit?* If the answer involves a PRNG or a shorter seed, it is **not** a one-time pad—it is an unreviewed homegrown stream cipher.

### Check yourself

<details class="answer">
<summary>What are three signs a cryptographic product announcement is "snake oil"?</summary>

(1) Reliance on a secret or proprietary algorithm, (2) bragging about absurd key lengths or buzzwords like "military-grade 4096-bit AES", and (3) claiming to be "unbreakable" with no peer-reviewed paper, formal security reduction, or independent third-party audit.
</details>

<details class="answer">
<summary>Where should you check first when an advertised new cryptographic break makes headlines?</summary>

The **IACR Cryptology ePrint Archive**, the authors' official paper and proof-of-concept parameters, and independent cryptographer commentary (rather than press releases), checking whether the attack is *practical* or only breaks reduced-round / weak-parameter variants.
</details>

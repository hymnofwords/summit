## The 60-second version

Cryptography is never purely mathematics. Who may build, export, patent, standardize and legally use strong encryption has been contested for five decades—from the 1970s DES controversy and 1990s Clipper chip key-escrow battle to modern debates over client-side scanning and lawful access. Understanding the agencies (NSA, NIST, IETF, ISO), export regimes (ITAR, EAR, Wassenaar), expired patent chokepoints (RSA, Diffie–Hellman, Schnorr), and open research communities explains why today's cryptographic stack looks the way it does.

## Use this when

- You need context on why a standard was chosen, delayed, or withdrawn (such as Dual_EC_DRBG or Skipjack).
- You are evaluating a "lawful access", key-escrow, or exceptional-access proposal technically.
- You want to verify whether a historical patent, export rule, or compliance standard (FIPS 140-3, Common Criteria) still applies.
- You are assessing a vendor claim of "unbreakable" or "military-grade" cryptography.

### Who should have a spare key?

A museum wants staff to recover its archive when a curator retires. The curator also keeps a private diary. The same recovery feature would have very different consequences for those two collections.

List the owner of each collection, the people expected to retain access and the people entitled to authorise recovery. Then imagine the decision being reviewed a year later. What record would explain who approved it and why? Those questions turn an abstract policy debate into choices about specific people and records.

## When you're stuck on a problem like this

Separate the **mathematical property** from the **trust boundary** and the **legal rule**:

1. Ask who holds the keys—only the endpoints, or a third party (escrow agent, vendor, CA, government)?
2. Ask how the algorithm was vetted—open competition with public cryptanalysis (AES, SHA-3, ML-KEM), or closed design?
3. Ask whether the restriction is obsolete (1990s 40-bit export limits, expired RSA/Schnorr patents) or active (dual-use export notices, country-specific import licensing).
4. Remember the core engineering asymmetry: you cannot mathematically build a backdoor that only "good guys" can ever use.

<details class="answer">
<summary>A standard is public. Does that tell you who can approve an exception at your school?</summary>

The published text describes agreed requirements. Local governance assigns responsibility for applying them, documenting exceptions and reviewing decisions. Look for that authority in the school's policy.
</details>

## Cheat card

| Arena | Key milestones & entities | Modern status (2026) |
|---|---|---|
| Standards | DES (1977), AES (2001), Dual_EC_DRBG (2006–2014), SHA-3 (2015), ML-KEM/ML-DSA/SLH-DSA (2024) | Open NIST/IETF/ISO competitions dominate; Dual_EC permanently withdrawn |
| Key escrow | Clipper chip / Skipjack (1993–1996), Blaze LEAF attack (1994), Capstone, Fortezza | Hardware escrow abandoned; debates resurfaced as client-side scanning |
| Export controls | US ITAR munitions list → EAR (1996–2000), *Bernstein v. US* (1999), Wassenaar Arrangement | Mass-market open crypto largely free from US export licenses; dual-use reporting remains |
| Patents | DH/Hellman–Merkle (1997), RSA (2000), Schnorr (2008), IDEA (2012), Certicom ECC (expired) | Classic 1990s patents expired; patent hygiene still watched in PQC & standards |
| Community | IACR, EFF, Cypherpunks, IETF CFRG, Real World Crypto | Peer-reviewed open specs + reference test vectors are the credibility bar |

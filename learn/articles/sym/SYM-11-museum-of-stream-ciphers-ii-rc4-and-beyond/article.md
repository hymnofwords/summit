## The 60-second version

For twenty years **RC4** encrypted half the web and every Wi-Fi packet—until its **non-uniform shuffle**, **second-byte zero bias** ($2/256$ instead of $1/256$), **WEP related-key collapse (FMS)**, **Bar-Mitzvah** invariant biases, and **NOMORE** multi-byte biases forced **RFC 7465 (2015)** to ban it from TLS forever. The **eSTREAM** competition replaced the entire 1990s shelf (**SEAL**, **WAKE**, **Sober**) with clean software ciphers (**Rabbit**, **HC-128**, **Salsa20**)—culminating in **ChaCha20** (`RFC 8439`) and **XChaCha20** (192-bit nonce!).

## Use this when

- You need to explain **precisely** why RC4 is banned in TLS, SSH, Kerberos, and Wi-Fi (WEP/TKIP).
- You encounter **Rabbit**, **HC-128**, **Salsa20**, **ChaCha20**, **XChaCha20**, **SEAL**, or **Sober** in libraries or specs.
- You are comparing provably secure PRGs (**Blum–Blum–Shub**, **Blum–Micali**) with practical ARX stream ciphers.

### What travels between calls?

A historical stream generator fills a small buffer and later fills another. How does it know where to continue when the first buffer has already been handed to the caller?

The generator retains internal state, much as a reader keeps a bookmark after returning a page of notes. Initialisation sets up that state. Generating output advances it. In a museum description, separate the storage used for the state from the caller's output buffer. Their sizes answer different questions.

## When you're stuck on a problem like this

Match the stream cipher to its era and status:

1. **Pre-2000 byte-swap/shuffle design (RC4, SEAL, WAKE, Sober)?** Suspect KSA/IV biases and forbid in new code.
2. **eSTREAM software portfolio (Salsa20, Rabbit, HC-128, SOSEMANUK)?** Mathematically sound; check nonce length (64-bit vs 96-bit vs 192-bit!).
3. **Production default in 2026?** Use **ChaCha20-Poly1305** (`96-bit` counter nonce) or **XChaCha20-Poly1305** (`192-bit` random nonce).

<details class="answer">
<summary>Why can a historical test vector remain useful for a retired algorithm?</summary>

A test vector records a particular input and expected output. It can help a curator check that an old file reader reproduces the documented behaviour. Passing that check establishes compatibility with the example, not suitability for new data.
</details>

## Cheat card

| Cipher | Year | Key / Nonce | Core idea | Status (2026) |
|---|---|---|---|---|
| **RC4** | 1987 | 40–2048b / none! | 256-byte shuffle (KSA + PRGA) | **BANNED** (`RFC 7465`, 2015; FMS, Bar-Mitzvah, NOMORE) |
| **SEAL** | 1993 | 160b / 32b | SHA-1-based PRF tables, random access | **Retired** (distinguisher by Handschuh–Gilbert) |
| **Sober** (t16/t32/128) | 1999–03 | 128b / var | Word-oriented LFSR + non-linear filter | **Obsolete** (superseded by eSTREAM) |
| **Rabbit** (eSTREAM) | 2003 | 128b / 64b | 512-bit coupled chaos-style state + counters | **Sound** (`RFC 4503`), rarely used |
| **HC-128** (eSTREAM) | 2004 | 128b / 128b | Two 512-word secret tables (cache timing!) | **Sound** mathematically, table-based |
| **Salsa20** (eSTREAM) | 2005 | 128–256b / 64b | 20-round 32-bit ARX quarter-rounds | **Sound** (XSalsa20 in NaCl) |
| **ChaCha20** | 2008 | 256b / 96b | Improved Salsa20 diffusion per round | **Gold standard** (`RFC 8439`, TLS 1.3, WireGuard) |
| **XChaCha20** | 2008+ | 256b / **192b** | `HChaCha20` subkey derivation + ChaCha20 | **Gold standard** for random nonces (`libsodium`) |
| **Blum–Blum–Shub** | 1986 | Modulus $N=pq$ | $x_{i+1} = x_i^2 \bmod N$, output LSB | **Theory only** (extremely slow; quantum-broken) |

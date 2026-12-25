## The 60-second version

Encrypting twice with independent $k$-bit keys does **not** give $2k$ bits of security: a **meet-in-the-middle (MITM)** attack breaks Double-DES in about **$2^{57}$** work and **$2^{56}$** memory instead of $2^{112}$! That is why **Triple DES (3DES)** used three stages (**EDE**: Encrypt–Decrypt–Encrypt), delivering at most **112-bit** effective security—and still failed the **64-bit block limit** (**Sweet32**). Meanwhile, cheap **key whitening** (**DES-X** and **Even–Mansour**) boosts key-search resistance without extra rounds, and **cipher cascades** guarantee security at least as strong as the strongest cipher in the chain (under independent keys).

## Use this when

- You need to calculate the true time and memory complexity of a stacked/multiple encryption scheme.
- You are explaining why **Double-DES** was never used, why **3DES** gives 112 bits (not 168), or why NIST **withdrew 3DES in January 2024**.
- You are designing hybrid or defense-in-depth encryption (combining two independent primitives).

### Counting layers in an archive

A file is encrypted by a document app and then saved on an encrypted drive. You unlock the drive. Can you immediately read the document?

The outer layer makes the stored file available, but the file still contains the app's encrypted document. The two layers protect different boundaries. A copied file can leave the drive while retaining its document protection. To understand a layered system, trace which keys are available at each stage and who controls them.

## When you're stuck on a problem like this

Ask three questions for any cipher stack:

1. **Where can an attacker cut the stack in half?** Compute forward from $P$ and backward from $C$ to find the MITM cost ($T = 2^a + 2^b$, $M = 2^{\min(a,b)}$).
2. **Did the block size grow?** Encrypting 3 times does **nothing** to increase a 64-bit block—birthday collisions still hit at $2^{32}$ blocks (32 GB)!
3. **Are the keys independent and non-colliding?** Reusing $K_1 = K_3$ drops 3DES from 112-bit to ~80-bit (known-plaintext van Oorschot–Wiener) or 112-bit (2TDEA).

<details class="answer">
<summary>Two layers use keys held by two different departments. Can a single department promise a complete restore on its own?</summary>

Only if it has an authorised way to obtain both services. Restoring the outer layer leaves the inner one in place. A recovery exercise should include both departments and verify the final readable document.
</details>

## Cheat card

| Construction | Key bits | Best general attack (time / memory) | Block size | Status (2026) |
|---|---|---|---|---|
| **Single DES** | 56 | $2^{56}$ / negligible | 64-bit | Broken (1998) |
| **Double DES** | 112 | **$2^{57}$** / $2^{56}$ (MITM) | 64-bit | **Never use** |
| **2-key 3DES (2TDEA)** | 112 | $2^{80}$ (with $2^{40}$ KP) / $2^{112}$ (low data) | 64-bit | **Withdrawn** |
| **3-key 3DES (3TDEA)** | 168 | **$2^{112}$** / $2^{56}$ (MITM) + Sweet32! | 64-bit | **Withdrawn Jan 2024** (legacy decrypt only) |
| **DES-X** (whitening) | $56+64+64=184$ | $\approx 2^{118}$ / $2^{32.5}$ KP (Kilian–Rogaway) | 64-bit | Historical; still weak block size |
| **Even–Mansour** | $2n$ (public $P$) | $2^{n/2}$ (time $\cdot$ data = $2^n$) | $n$-bit | Core proof tool (used in ChaCha/AES proofs) |
| **Cascade** ($E_{K_2}^{(2)} \circ E_{K_1}^{(1)}$) | $k_1 + k_2$ | At least as strong as the **strongest** cipher! | $n$-bit | Sound defense-in-depth (with independent keys) |

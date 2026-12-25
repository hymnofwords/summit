## The 60-second version

Public-key cryptography is far richer than RSA and Diffie–Hellman. **Merkle–Hellman knapsacks** (1978) collapsed under **Shamir's 1982 lattice break**. **Rabin** proved encryption as hard as factoring—yet raw decryption acts as a factoring oracle! **ElGamal** and **Paillier** brought **probabilistic, homomorphic encryption** (crucial for e-voting and MPC). **McEliece** (1978, codes) and **NTRU** (1996, lattices) survived decades to power the **post-quantum era**, while **Goldwasser–Micali** (1982) invented modern **semantic security**.

## Use this when

- You need **additive homomorphism** (**Paillier**, or exponential **ElGamal**) for tallying votes or MPC.
- You want to understand the classic origins of **code-based** (**McEliece**) and **lattice-based** (**NTRU**) encryption.
- You encounter **Rabin**, **Merkle–Hellman knapsack**, **Goldwasser–Micali**, or **Blum–Goldwasser** in exams, CTFs, or papers.

### What does the public operation produce?

Two library examples both begin with a recipient's public key. One accepts a message. The other returns a shared secret and a small package for the recipient. Why do their interfaces differ?

The second example is a key encapsulation mechanism. The recipient uses the package and a private key to recover matching secret material. The application then uses derived keys to protect the message. When comparing public-key systems, write down the inputs and outputs before trying to match the mathematical notation.

## When you're stuck on a problem like this

Identify the **trapdoor + mathematical property**:

| System | Year | Trapdoor / Hard problem | Special property / Fate |
|---|---|---|---|
| **Merkle–Hellman Knapsack** | 1978 | Disguised superincreasing sum | **BROKEN** (Shamir 1982, LLL lattice reduction) |
| **Pohlig–Hellman** | 1978 | Symmetric exponent mod prime $p$ | Symmetric cipher (not PK!), slow; obsolete |
| **Rabin** | 1979 | Squaring mod $N=pq$ ($\equiv$ factoring!) | **4 roots**; bare decrypt oracle factors $N$! |
| **ElGamal** | 1985 | Discrete log / DDH | Probabilistic; **multiplicatively homomorphic**; voting/threshold |
| **Paillier** | 1999 | Composite residuosity mod $N^2$ | **Additively homomorphic** ($E(m_1) E(m_2) = E(m_1 + m_2)$)! |
| **McEliece** | 1978 | Scrambled binary Goppa code | **PQ-safe**, tiny ct, huge pk (Classic McEliece) |
| **NTRU** | 1996 | Shortest vector in polynomial lattice | Fast, compact, **PQ-safe** (basis for Falcon!) |
| **Goldwasser–Micali** | 1982 | Quadratic residuosity mod $N=pq$ | First **semantically secure** PK scheme (1 bit/ct; XOR homomorphic) |
| **Blum–Goldwasser** | 1984 | QR / Blum integer BBS stream | Compact probabilistic encryption |
| **LUC / Finite automata** | 1990s | Lucas sequences / FAPK | Historical curiosities; LUC breaks like RSA |

<details class="answer">
<summary>A library returns a public package and a shared secret. Which one belongs in the outgoing message?</summary>

The encapsulation package travels to the recipient. The shared secret stays local and feeds the specified derivation process. The recipient obtains the corresponding secret using its own private key and the package.
</details>

## Cheat card

- **Need $E(m_1) \cdot E(m_2) = E(m_1 + m_2)$?** → **Paillier** (or **Exponential ElGamal** for small sums).
- **Need $E(m_1) \cdot E(m_2) = E(m_1 \cdot m_2)$?** → Textbook **RSA** or **ElGamal** (remember: raw homomorphic schemes are **malleable**, NOT CCA-secure!).
- **Need quantum resistance?** → **ML-KEM**, **Classic McEliece**, **NTRU** (NOT ElGamal, Rabin, Paillier, or GM!).

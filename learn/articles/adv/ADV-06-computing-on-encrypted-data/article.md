## The 60-second version

**Homomorphic Encryption (`HE`)** lets an untrusted cloud server compute functions **directly on encrypted data**—returning an encrypted answer that only the secret-key holder can decrypt! **Partial HE** supports **only one** operation (RSA/ElGamal multiply; **Paillier** adds). **Leveled / Somewhat HE** (`BGV`, `BFV` for exact integers; **`CKKS`** for approximate floats/ML!) supports **both** addition AND multiplication up to a fixed **noise budget**. **Fully Homomorphic Encryption (`FHE`)** uses **Craig Gentry's bootstrapping** (running decryption *inside* the encryption!) to refresh noise endlessly—making **`TFHE`** fast enough for arbitrary Boolean gates!

## Use this when

- You need to **outsource computation to a single untrusted server** with **zero client interaction** during computation (private database lookups, encrypted ML inference, private genomics).
- You only need **sums** → use **Paillier** (fast & simple!).
- You need **exact integer arithmetic** → **`BGV` / `BFV`**. **Floating-point / neural nets** → **`CKKS`**. **Comparisons / arbitrary Boolean branching** → **`TFHE`**!

### Adding before opening

A teacher encrypts two scores, 7 and 9, and sends them to a service that supports encrypted addition. What would count as a successful result?

The service returns another ciphertext. When the teacher decrypts it, the result should be 16. The service did not need to see either score to perform that operation. Now ask for the larger score instead. Comparing two values is a different computation, so support for addition alone cannot promise that result.

## When you're stuck on a problem like this

Diagnose the **noise & scheme type**:

1. **Do you only add (e.g., tallying votes)?** Don't pay FHE overhead—use **Paillier** or **exponential ElGamal**!
2. **Do multiplications blow up ciphertext decryption?** Noise grows **additively** on addition, **multiplicatively** on multiplication—you ran out of **noise budget**! Either increase modulus $q$ (leveled), reduce multiplicative depth, or run **bootstrapping**!
3. **Need to run `if x > y` or `ReLU`?** `BGV/BFV/CKKS` hate non-polynomial comparisons—use **`TFHE`** (programmable bootstrapping evaluates arbitrary lookup tables!) or switch to **MPC**!

<details class="answer">
<summary>Who should receive the result of a computation on encrypted marks?</summary>

The design must name the party authorised to decrypt the result. The computing service can return an encrypted total without seeing the marks. Giving someone the decryption capability is a separate decision from asking them to run the calculation.
</details>

## Cheat card

| Tier / Scheme | Ops supported | Exact or approx? | Quantum safe? | Best real-world use |
|---|---|---|---|---|
| **Textbook RSA / ElGamal** | Multiply only (PHE) | Exact | No (Shor) | Historical / e-voting (exp. ElGamal adds) |
| **Paillier** | **Add only** (PHE) | Exact mod $N$ | No (Shor) | E-voting tallies, threshold ECDSA, simple sums |
| **BGV / BFV** | Add + Mult (Leveled / FHE) | **Exact integers** | **Yes** (RLWE) | Private SQL, analytics, counts |
| **CKKS** | Add + Mult (Leveled / FHE) | **Approximate floats** | **Yes** (RLWE) | Encrypted ML inference, statistics |
| **TFHE** | Binary/small-int gates + LUT | Exact | **Yes** (LWE/RLWE) | Arbitrary circuits, fast **bootstrapping (~ms)**, comparisons |

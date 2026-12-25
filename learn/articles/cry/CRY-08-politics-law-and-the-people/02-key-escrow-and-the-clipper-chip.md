---
id: CRY-08.02
title: "Key escrow and the Clipper chip"
level: L2
hard: false
prereqs: []
cues: ["Clipper chip", "key escrow", "LEAF", "Capstone", "Skipjack", "Matt Blaze", "exceptional access", "lawful access"]
---

In April 1993, the US government announced the **Clipper chip** (officially the `MYK-78` Escrowed Encryption Standard, `FIPS 185`): a tamper-resistant hardware processor for secure telephone encryption using a **classified** cipher named **Skipjack** (80-bit key, 64-bit block). The catch was built into the silicon: a government-accessible backdoor called **key escrow**.

### How Clipper's key escrow worked

Each Clipper chip was programmed during manufacture with a unique 80-bit **unit key** $U$, split by XOR into two random 80-bit halves:

$$U = U_1 \oplus U_2$$

One half ($U_1$) was stored in escrow at **NIST** (Department of Commerce), and the other half ($U_2$) at the **Automated Systems Division** (Department of the Treasury). Law enforcement presenting a wiretap warrant would collect both halves, XOR them to reconstruct $U$, and recover the call's session key $K$.

```text
Alice's Clipper phone                   Bob's Clipper phone
  1. Generate session key K (80 bits)
  2. Encrypt K under unit key U -> E_U(K)
  3. Build LEAF (128 bits):
       [ E_U(K) (80b) | Unit ID (32b) | Authenticator (16b) ]
  4. Encrypt LEAF under family key F -> E_F(LEAF)
  5. Send E_F(LEAF) || E_K(voice) ------------> 6. Decrypt LEAF with F, verify 16-bit checksum
                                                 7. Proceed with encrypted voice call
```

Every encrypted phone call had to begin by transmitting the **Law Enforcement Access Field (LEAF)**:

- `E_U(K)` (80 bits): the call's session key encrypted with the sender's unique device key $U$.
- `UID` (32 bits): the chip's serial identifier so agents knew which $U_1, U_2$ pair to fetch.
- `Authenticator` (16 bits): a checksum binding the LEAF to the call's IV/key so callers could not strip or fake it.

All 128 bits were then encrypted under a **family key** $F$ shared by every Clipper chip in the series. Wiretappers possessing $F$ could decrypt the LEAF, look up `UID`, obtain $U = U_1 \oplus U_2$ from the two escrow agencies, decrypt $K$, and listen to the call.

### Matt Blaze's 1994 LEAF flaw

In 1994, cryptographer Matt Blaze (at AT&T Bell Labs) discovered a clean way to defeat the escrow mechanism while keeping two Clipper phones communicating securely. Because the LEAF authenticator was only **16 bits long**, a modified phone could:

1. Generate a valid session key $K$ and encrypt voice traffic normally.
2. Replace the transmitted LEAF with random garbage values until the 16-bit authenticator happened to match the receiving chip's check.
3. Because $2^{16} = 65{,}536$ trials took less than a second on a Clipper chip, Alice could connect to Bob with a **completely unrecoverable fake LEAF**—valid to Bob's hardware, useless to wiretappers.

Notice that even without that 16-bit bug, any user who wanted to evade escrow could simply **super-encrypt** their voice data *before* feeding it into the Clipper chip. Key escrow only intercepted users who complied with the approved hardware.

### Capstone, Fortezza, and Clipper's fate

Clipper was followed by **Capstone** (`MYK-80`), a chip adding public-key exchange (`KEA`, Key Exchange Algorithm) and signatures (`DSA`) plus SHA-1 alongside Skipjack, packaged into **Fortezza** PC cards for US government networks. Commercial buyers overwhelmingly rejected escrowed hardware due to surveillance fears, single-point-of-failure risks, and export disadvantages. By 1996, Clipper was effectively dead commercially; in June 1998, the NSA **declassified Skipjack** (`FIPS 185` was later withdrawn).

### The modern echo: client-side scanning and exceptional access

Although tamper-resistant phone escrow chips failed, the same policy question returns every decade under new names:

| Era | Proposal | Core technical mechanism | Primary security objection |
|---|---|---|---|
| 1993–1996 | Clipper / EES | Split hardware unit key (`U1 XOR U2`) held by two agencies | Escrow concentration creates high-value insider/theft targets; bypassable by super-encryption |
| 1997–1999 | "Key Recovery" / Clipper II & III | Software key recovery agents & corporate escrow | Complex global PKI; breaks forward secrecy; massive breach surface |
| 2015–present | "Exceptional access" / Ghost users | Silent extra recipient key added to E2EE group chats or backups | Undermines key transparency and authentication; attackers can abuse the extra key |
| 2021–present | Client-side scanning (CSS) | Perceptual/hash matching on device before E2EE transmission | Creates an on-device oracle; adversarial hash collisions & scope creep beyond stated targets |

As cryptographers summarized in the landmark 1997 *Risks of Key Recovery* paper and the 2015 *Keys Under Doormats* report: adding an exceptional-access mechanism to a distributed cryptographic system necessarily **increases system complexity, weakens forward secrecy, and expands the attack surface** for every legitimate user—without stopping determined adversaries from switching to un-escrowed open-source software.

### Toy demo: splitting a unit key into two escrow shares

```python
import secrets

# For learning only: demonstrates 2-of-2 XOR key escrow splitting.
unit_key = secrets.token_bytes(10)  # 80-bit Clipper unit key U
share_nist = secrets.token_bytes(10)  # U1 held by Agency 1
share_treasury = bytes(a ^ b for a, b in zip(unit_key, share_nist))  # U2 held by Agency 2

# Neither share alone reveals anything about unit_key.
# Together, agencies reconstruct U = U1 XOR U2:
recovered = bytes(a ^ b for a, b in zip(share_nist, share_treasury))
assert recovered == unit_key
print("Escrow shares created:", share_nist.hex(), share_treasury.hex())
print("Reconstructed matches U:", recovered == unit_key)
```

```output
Escrow shares created: 9e4b7c12a0f1d38805bc 22a13f6e4590c8113f42
Reconstructed matches U: True
```

*(Hex values will differ on every run because `secrets.token_bytes` draws fresh OS randomness.)*

### Check yourself

<details class="answer">
<summary>Why did a 16-bit authenticator in the LEAF field break Clipper's escrow guarantee?</summary>

An attacker could search over random rogue LEAFs until one passed the 16-bit checksum check ($2^{16} = 65{,}536$ expected tries, taking under a second). The receiving chip accepted the call and decrypted voice traffic normally, while law enforcement could not recover the session key from the forged LEAF.
</details>

<details class="answer">
<summary>Why does key escrow conflict with forward secrecy?</summary>

Forward secrecy ensures that compromising a long-term key later cannot decrypt past recorded sessions. Escrow requires storing long-term recovery material capable of decrypting recorded past ciphertexts—meaning a single future breach of the escrow database exposes historical traffic retroactively.
</details>

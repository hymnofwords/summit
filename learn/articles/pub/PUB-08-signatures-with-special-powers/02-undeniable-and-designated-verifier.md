---
id: PUB-08.02
title: "Undeniable, designated-confirmer and designated-verifier signatures"
level: L6
hard: false
prereqs: []
cues: ["undeniable signature", "Chaum-van Antwerpen", "designated verifier", "designated confirmer", "zero-knowledge confirmation", "denial protocol"]
---

Standard signatures are **universally verifiable**—which is sometimes a **privacy bug**! If you sign a private software license, legal memo, or vote, you may **not** want strangers able to prove you signed it.

### Undeniable signatures (Chaum & van Antwerpen, 1989)
Verification requires an **interactive zero-knowledge protocol** with the signer:
- **Setup:** Prime $p$, generator $g$, secret $x$, public key $y = g^x \bmod p$. Signature on $m$ is $s = m^x \bmod p$.
- **Why you can't verify alone:** Without $x$, checking whether $\log_g y = \log_m s$ is the **DDH problem**—indistinguishable from random!
- **Confirming:** Alice runs a ZK proof of discrete-log equality proving $\log_g y = \log_m s$.
- **Denying a forgery (crucial!):** If Bob fakes $s' \neq m^x$, Alice cannot simply stay silent (or a judge thinks she refused to confirm her own signature!). She runs a **disavowal protocol** proving $\log_g y \neq \log_m s'$.

### Designated-Confirmer & Designated-Verifier signatures
- **Designated-confirmer (Chaum, 1994):** Fixes the "what if Alice disappears or refuses to cooperate?" flaw by naming a **trusted confirmer** who can verify signatures without the power to forge new ones.
- **Designated-verifier (Jakobsson, Sako, Impagliazzo, 1996):** Alice creates a signature that **ONLY Bob** believes—because the signature proves:
  > *"Either Alice signed $m$, **OR** I know Bob's secret key $sk_B$!"*
  Bob knows *he* didn't generate it, so he is 100% convinced Alice signed it—yet if Bob shows it to Carol, Carol shrugs: *"You could have forged that yourself!"* (**Non-transferable!** Vital for **coercion resistance** and **deniable authentication**!)

### Inside Chaum–van Antwerpen's confirmation protocol (and the blackmail caveat!)

How does Alice prove $s = m^x \bmod p$ without leaking $x$ (and without letting Bob use the transcript to prove it to Carol)?

1. **Challenge (Bob):** Pick two random scalars $a, b \in \mathbb{Z}_q$ and send $c = m^a \cdot g^b \bmod p$.
2. **Response (Alice):** Compute $d = c^x \bmod p = s^a \cdot y^b \bmod p$ and send $d$ back.
   *(Wait—if Alice sends $d$ first, Bob could cheat by preparing $c$ cleverly! In the real protocol, Alice commits to $d$, Bob opens $(a, b)$ to prove $c$ was honestly formed, and only then does Alice reveal $d$!)*
3. **Check:** Bob verifies $d \stackrel{?}{=} s^a \cdot y^b \bmod p$!

**Subtle attack — Mafia / parallel blackmail:** Because confirmation is *interactive*, an attacker could forward Bob's live challenge directly to Alice (a relay!) so Carol watches Alice answer live—just like the Mafia attack in [[ADV-03.05]]!

### Comparing signature privacy properties

| Signature Type | Who can verify? | Non-transferable? | Signer needed online? | Classic use case |
|---|---|---|---|---|
| **Standard (ECDSA / Ed25519)** | Anyone | No (publicly provable) | No | TLS, code signing, legal docs |
| **Undeniable (Chaum 1989)** | Only via signer | Yes (interactive) | **Yes** (or confirmer) | Proprietary software licensing |
| **Designated-Confirmer (1994)** | Via trusted confirmer | Yes | Confirmer only | Escrowed private contracts |
| **Designated-Verifier (1996)** | **Only designated Bob** | **Yes** (even non-interactive!) | No | Coercion-free quotes, whistleblowing |

*(Note: in **strong** designated-verifier signatures (`SDVS`), not even Carol watching a ciphertext can verify Bob received a real signature vs simulated garbage—requiring Bob's private key just to check validity!)*

### Check yourself

<details class="answer">
<summary>Why does an undeniable signature require a separate "disavowal" protocol?</summary>

Because if a signer simply refused to confirm a signature, observers couldn't tell whether the signature was a forgery or a genuine signature the signer was dishonestly denying. The disavowal protocol proves in zero knowledge that the signature is genuinely invalid.
</details>

<details class="answer">
<summary>Why can't Bob convince a third party Carol using a designated-verifier signature from Alice?</summary>

Because the proof is a **disjunction** ("Alice's key OR Bob's key"): Bob knows his own secret key and can simulate an indistinguishable transcript himself—making the signature non-transferable to anyone else.
</details>

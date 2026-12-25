---
id: ADV-03.05
title: "Identity tricks: grandmaster, Mafia and relay attacks"
level: L5
hard: false
prereqs: []
cues: ["Mafia fraud", "terrorist fraud", "relay attack", "chess grandmaster", "distance bounding", "keyless entry"]
---

A zero-knowledge proof guarantees **nobody steals your secret**—it does **NOT** guarantee the prover sitting in front of you is the *actual owner* of the secret!

### The Chess Grandmaster / Mafia Fraud (Desmedt, 1988)
Just like a novice playing **two chess grandmasters** simultaneously (copying Kasparov's move onto Karpov's board, and vice versa!), an attacker **Mallory** stands between **Alice's smart card** (e.g., inside her pocket) and a **store terminal** (Bob):

```text
Bob (store terminal) <--- Mallory (relay!) ---> Alice (smart card in pocket)
    challenge e  ------>  forwards e   ------>
                 <------  forwards z   <------  valid ZK response z!
```

Mallory **never learns Alice's secret key**—yet successfully unlocks her car or pays for groceries!

- **Real-world example today:** **Car keyless-entry relay thefts** (amplifying NFC/LF radio between a key fob inside a house and a car parked outside!).
- **Defense — Distance Bounding (Brands & Chaum, 1993):** Rapid single-bit challenge–response rounds timed at **nanosecond resolution** using **Ultra-Wideband (`UWB`)**: speed of light ($30\text{ cm/ns}$) proves the key fob is genuinely within ~1–2 meters!
- **Terrorist fraud:** Alice *intentionally helps* Mallory authenticate without giving Mallory her permanent secret key (countered by binding responses so leaking two transcripts exposes Alice's long-term key!).

### Worked physics calculation: UWB distance bounding

Light and radio waves travel at $c \approx 3 \times 10^8\text{ m/s}$, which is **30 cm per nanosecond** (about **1 foot per nanosecond**). In a distance-bounding exchange, the verifier starts a hardware timer the instant it sends a random 1-bit challenge $c_i$ and stops the timer when response bit $r_i$ arrives. Subtracting the prover's fixed processing delay $t_{\text{proc}}$ yields the upper bound on physical distance:

$$d \le \frac{c \cdot (\Delta t - t_{\text{proc}})}{2}$$

(Division by 2 accounts for the **round trip**!) Look at how tight the timing margins are:

| Round-trip excess ($\Delta t - t_{\text{proc}}$) | Max possible distance $d$ | Real-world meaning |
|---|---|---|
| **6.7 ns** | **1.0 m** | Key fob right beside car door |
| **13.3 ns** | **2.0 m** | Acceptable entry envelope |
| **67 ns** | **10.0 m** | Key fob sitting inside house entryway (blocked!) |
| **333 ns** | **50.0 m** | Street-side relay attack (blocked!) |

Why can't a relay attacker simply use faster cables? Radio in air already moves at $c$, and **copper/fiber** slows signals down to $\approx 0.67c$! The **only** way to beat the timer is to guess the challenge bit $c_i$ *early*—which succeeds with probability $1/2$ per bit, or $2^{-k}$ across $k$ rapid single-bit rounds (e.g., $k = 40 \implies < 10^{-12}$!).

### Comparing the three classic ID-attack families

| Attack | Prover's role | Attacker's goal | Effective defense |
|---|---|---|---|
| **Impersonation** | Absent / offline | Pass verifier without `sk` | Strong ZK ID (Schnorr / Guillou–Quisquater) |
| **Mafia / relay fraud** | Unwitting victim | Authenticate *as* Alice while Alice is far away | **Distance bounding (`UWB`)** + user presence tap |
| **Terrorist fraud** | Colludes with attacker | Help attacker pass without handing over `sk` | Leak-`sk`-on-double-response binding + distance bounding |

### Subtle implementation traps in distance bounding

- **Processing-delay jitter:** If a microcontroller takes 100 ns extra on some challenges (cache miss or interrupt), the attacker can pre-compute or mask relay delay inside that slop window! That is why **IEEE 802.15.4z UWB** uses dedicated hardware timestamping with strict nanosecond bounds.
- **No session binding after proving proximity:** Proving a phone is close during Step 1 is useless if Step 2 lets a remote attacker hijack the unauthenticated payment command! Modern EMV/FIDO2 protocols bind the cryptographic proof to the **exact transaction amount, merchant, and TLS channel**.

### Check yourself

<details class="answer">
<summary>Why doesn't using a zero-knowledge identification protocol stop a Mafia/relay attack?</summary>

Because the relay attacker never tries to *extract* or *forge* the secret—they simply forward the verifier's live challenge directly to the real owner's device and relay back the genuine response. Only **physical distance bounding** (e.g., UWB time-of-flight) or explicit **user-intent confirmation + session binding** stops relays!
</details>

<details class="answer">
<summary>In UWB distance bounding, why can a single-bit round-trip excess of just 67 ns betray a relay attacker across a house?</summary>

Radio signals travel at most 30 cm per nanosecond; dividing the round trip by 2 means 67 ns corresponds to roughly **10 meters** of physical separation—far outside the 1–2 meter door-handle zone!
</details>

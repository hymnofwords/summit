---
id: NET-07.04
title: "DNSSEC, cache poisoning and operational failures"
level: L3
hard: true
prereqs: ["NET-07.02", "NET-07.03"]
cues: ["DNSSEC", "cache poisoning", "Kaminsky attack", "RRSIG", "DNSKEY", "DS record", "NSEC", "NSEC3", "split-horizon", "bailiwick"]
---

Plain DNS relies solely on matching a **16-bit transaction ID** (65,536 possibilities) and UDP source port to accept replies. That weakness enabled devastating **cache poisoning** attacks — and motivated **DNSSEC**.

### Cache poisoning and the Kaminsky attack (2008)

If an attacker tricks a recursive resolver into querying `bank.example.` while flooding thousands of forged UDP replies claiming `bank.example. IN A 6.6.6.6`, winning the 1-in-65,536 ID guess poisons the resolver's cache for *all* users behind it!

Originally, defenders assumed attackers only got *one chance per TTL*. Dan Kaminsky shattered that assumption:
1. Query the resolver for a **never-cached random subdomain** (`r8291.bank.example.`).
2. Simultaneously flood forged replies containing an **`NS` referral** claiming `bank.example. NS evil.attacker.` with glue `6.6.6.6`.
3. Even if the attempt misses, the attacker simply switches to `r8292.bank.example.` — retrying **thousands of times per second** until poisoning the entire `bank.example.` zone!

Immediate defenses: **UDP source port randomization** (adds ~14–16 extra bits of entropy, raising guesses to ~1 billion), **bailiwick checking** (ignore out-of-zone glue records), and **0x20 case randomization**. The cryptographic permanent cure is **DNSSEC**.

### DNSSEC: cryptographic chain of trust

**DNSSEC (RFC 4033–4035)** signs DNS record sets (**RRsets**) with public-key cryptography (ECDSA P-256 or Ed25519). It provides **data origin authentication and integrity** — **not confidentiality** (queries remain readable unless paired with DoT/DoH).

Four new record types build a chain rooted in the hardcoded **root zone public key**:

| Record | Purpose |
|---|---|
| `RRSIG` | Cryptographic signature over one RRset (with validity start/expiration timestamps) |
| `DNSKEY` | Zone's public keys: **ZSK** (Zone Signing Key, signs records) and **KSK** (Key Signing Key, signs `DNSKEY`s) |
| `DS` | **Delegation Signer** — hash of the child's KSK stored *in the parent zone* |
| `NSEC` / `NSEC3` | **Authenticated denial of existence** (signed proof that a name doesn't exist) |

```text
Root KSK (pinned in every resolver)
   |-- signs --> Root DNSKEY & DS(com.)
                    |-- matches --> com. KSK / DNSKEY
                                       |-- signs --> DS(example.com.)
                                                        |-- matches --> example.com. KSK / ZSK
                                                                           |-- signs --> RRSIG(www.example.com A)
```

> [!why] Why NSEC3 hashes names
> `NSEC` signs ordered pairs (*"Nothing exists between `api.example.` and `blog.example.`"*), proving `auth.example.` doesn't exist — yet lets attackers **walk the entire zone** alphabetically! **`NSEC3`** replaces plaintext names with iterated salted SHA-1 hashes so resolvers can still prove non-existence without easily leaking every hostname.

### Real-world DNSSEC operational failures

DNSSEC's strictest failure mode is **self-inflicted outage**:
- **Expired `RRSIG`:** Signing automation stalls; validating resolvers return `SERVFAIL` worldwide.
- **Broken `DS` rollover:** Moving a domain to a new DNS host without removing/updating the parent's `DS` record breaks the chain immediately.
- **Bad system clock:** Checking `RRSIG` expiration requires accurate UTC time ([[DIS-04.01]]).

<details class="answer">
<summary>Check: Does enabling DNSSEC encrypt the domain names you visit against ISP eavesdropping?</summary>

**No.** DNSSEC only adds cryptographic signatures proving answers were not tampered with. Confidentiality requires encrypted transports like **DoT**, **DoH**, or **DoQ** ([[NET-07.03]]).
</details>

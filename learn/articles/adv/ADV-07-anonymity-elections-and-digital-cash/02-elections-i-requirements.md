---
id: ADV-07.02
title: "Elections I: requirements and simple protocol failures"
level: L4
hard: false
prereqs: []
cues: ["e-voting requirements", "blind signature voting", "two central facilities", "ballot stuffing", "receipt-freeness"]
---

Designing a **trustworthy electronic election** is arguably the hardest protocol problem in cryptography—because it demands **seemingly contradictory properties simultaneously**:

### The 12-point election checklist
1. **Eligibility:** Only registered voters vote.
2. **Uniqueness:** Each voter casts **at most one** ballot.
3. **Privacy / Secrecy:** Nobody learns how you voted.
4. **Integrity / Soundness:** No ballot can be altered, deleted, or forged.
5. **Individual Verifiability:** *You* can check your ballot was recorded as cast.
6. **Universal Verifiability:** *Anyone* (even losers!) can verify the final tally matches all cast ballots.
7. **Eligibility Verifiability:** Public proof every tallied ballot came from a legitimate voter.
8. **Receipt-Freeness:** You **cannot prove** how you voted to a vote buyer!
9. **Coercion Resistance:** Even if a bully watches your screen/demands your keys, you can deceive them!
10. **Software Independence:** A buggy/hacked voting machine cannot undetectably alter the outcome.
11. **Availability & Robustness:** Resilient to partial outages or malicious trustees.
12. **Accessibility & Usability:** Ordinary citizens can actually use it!

### Why simple protocols fail
- **Just email / sign your vote:** Breaks secrecy completely!
- **Blind-signature voting:** Voter gets a blinded ballot token from Registrar, unblinds, sends anonymously to Tallying Center. *Flaw:* If the Registrar creates **fake voters**, it can **stuff the ballot box** undetectably! Plus voter's unblinded token creates a **receipt**!
- **Two Central Authorities (Validator + Tallier):** Works *only* if they **never collude**—one phone call leaks every vote!

### Deep dive: the ballot-box stuffing & clash attacks

Even clever-looking designs break silently against realistic adversaries:

1. **No anonymous channel (`IP correlation`):** In blind-signature voting, suppose Alice obtains her blinded token at `10:02:11` from IP `203.0.113.9`, then unblinds and sends her ballot 3 seconds later from the *same IP*. The Tallying Center simply joins logs by timestamp/IP and learns **everybody's vote**!
2. **Clash attacks (Küsters, Truderung, Vogt, 2012):** If two voters who picked the same candidate are given **identical receipt hashes** (for instance, deterministic encryption or missing voter-unique randomness!), the voting server can discard one voter's ballot, replace it with its preferred candidate, and hand **both voters the exact same tracking code**—both check the bulletin board and walk away happy!
3. **Abstention leakage:** Suppose Alice doesn't vote, and the Registrar notices *only 99 of 100* registered tokens were cast. A corrupt Registrar can forge a valid 100th blind token on Alice's behalf with zero trace unless **public eligibility lists** prove strictly who voted!

### Comparing three historical voting designs

| Protocol | Privacy against server? | Stops ballot stuffing? | Receipt-free? | Main flaw |
|---|---|---|---|---|
| **Signed email ballot** | **None** | Yes | No | Zero secrecy |
| **Blind-signature ballot** | Yes (if anonymous channel) | **No** (corrupt registrar!) | No (token = receipt) | Unlinkability conflicts with auditability |
| **Two-agency split (Val + Tallier)** | Only if no collusion | Only if no collusion | No | Single subpoena / phone call breaks all |
| **E2E verifiable (Helios / Belenios)** | Yes (threshold trustees) | **Belenios** fixes via credentials | **No** (coercion risk) | Endpoint malware & remote vote buying |

*(Notice the fundamental design lesson: **software independence**—a term coined by Ron Rivest—means an undetected change or bug in voting software cannot cause an undetectable change in the election outcome. Cryptographic E2E protocols and paper-ballot audits both pursue software independence by radically different paths!)*

### Check yourself

<details class="answer">
<summary>What is the tension between "individual verifiability" and "receipt-freeness" in electronic voting?</summary>

To let voters verify their own ballot was counted accurately, systems often give them a tracking proof or receipt—yet that **same proof** can be shown to a briber or coercer to prove who they voted for!
</details>

<details class="answer">
<summary>How does a "clash attack" fool two voters who check their receipts on a public bulletin board?</summary>

If the system produces identical tracking receipts for two voters who cast the same vote, a malicious server can drop one ballot, stuff a replacement, and give **both voters the same receipt** pointing to the surviving entry. Adding voter-specific public randomness or unique pseudonyms prevents clashes.
</details>

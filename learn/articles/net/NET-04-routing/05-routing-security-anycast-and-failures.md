---
id: NET-04.05
title: "Routing security, RPKI, anycast and failure modes"
level: L3
hard: true
prereqs: ["NET-04.04"]
cues: ["BGP hijack", "route leak", "RPKI", "ROA", "ROV", "anycast", "blackholing", "route flapping", "convergence"]
---

BGP was designed in 1989 among a small circle of trusting network researchers. It carries **no built-in cryptographic proof** that an AS actually owns the IP prefix it announces, nor that its `AS_PATH` wasn't forged. That legacy causes dramatic global outages — and drives modern defenses.

### Prefix hijacking and route leaks

1. **Origin hijack (exact or sub-prefix):** A rogue or misconfigured AS announces a prefix belonging to another organization. Even worse is a **sub-prefix hijack**: the victim legitimately announces `198.51.100.0/22`, and the attacker announces `198.51.100.0/24`. Because **longest prefix match** always beats BGP policy and `AS_PATH` length, routers worldwide divert traffic to the attacker!
2. **Path manipulation:** An attacker keeps the victim's real origin ASN at the end of `AS_PATH` while forging a fake upstream link (e.g., claiming to be directly connected to the victim) to bypass origin validation.
3. **Route leak:** Violating Gao-Rexford valley-free rules, an AS mistakenly re-advertises a provider's or peer's routes to another provider, pulling huge volumes of global traffic through an under-provisioned network.

### RPKI and Route Origin Validation (ROV)

**RPKI (Resource Public Key Infrastructure, RFC 6811)** lets regional internet registries cryptographically sign **ROAs (Route Origin Authorizations)**: statements declaring *"Only ASN `X` may originate prefix `P` with maximum prefix length `maxLen`."*

RPKI-enabled routers fetch validated ROAs via RTR and classify every BGP announcement into one of three states:
- **Valid:** Prefix is covered by an ROA matching both origin ASN and `<= maxLen`.
- **Invalid:** Prefix is covered by an ROA, *but* either the origin ASN mismatches or the prefix is longer (more specific) than `maxLen`. **Drop the route.**
- **Unknown:** No ROA exists yet (accept cautiously with lower preference).

Note what RPKI/ROV does **not** catch: forged `AS_PATH` links or valley-free route leaks. Newer standards (**BGPsec** and **ASPA**) aim to close those gaps.

### IP anycast

BGP lets **multiple geographically distant sites** announce the exact same IP prefix simultaneously (e.g., DNS root servers `198.41.0.4`, Cloudflare `1.1.1.1`). Routers worldwide simply forward packets toward whichever instance looks topologically closest under BGP best-path rules.

Benefits of anycast:
- **Lower latency:** Users automatically hit a nearby point of presence (PoP).
- **DDoS absorption:** Attack traffic stays localized across dozens of edge sites instead of overwhelming one origin.
- **Automatic failover:** If a PoP withdraws its BGP announcement, global traffic shifts seamlessly to surviving PoPs.

> [!watch] Anycast and stateful TCP
> UDP protocols like DNS work effortlessly with anycast. Long-lived **TCP** connections risk resetting if BGP shifts routes mid-flow and a packet lands at a *different* PoP that lacks the connection state. Large CDNs mitigate this with **consistent-hashed edge load balancers** or **TCP/QUIC connection migration**.

### Common routing failure modes

| Failure | Symptom | Root cause / Fix |
|---|---|---|
| **Blackholing** | Traffic vanishes silently after a hop | Null route, broken `NEXT_HOP`, or hijacked prefix dropped at attacker |
| **Routing flap** | Routes oscillate up/down every few seconds | Failing optic or tight timers; apply **route flap damping** and BFD |
| **Slow convergence** | 30–120 s outage after BGP link cut | Path hunting across alternative `AS_PATH`s (`MRAI` timers) |
| **Loop (`TTL` expired)** | `traceroute` repeats same 2–3 router IPs | Conflicting static routes or redistribution loop |

<details class="answer">
<summary>Check: Victim AS100 has an RPKI ROA for `203.0.113.0/22` with `maxLength: 22`. Attacker AS666 announces `203.0.113.0/24` with origin AS100. What is its RPKI state?</summary>

**Invalid.** Even though the origin ASN (`AS100`) matches, the announced prefix length `24` exceeds `maxLength: 22`, so ROV-enforcing routers reject the spoofed sub-prefix hijack automatically.
</details>

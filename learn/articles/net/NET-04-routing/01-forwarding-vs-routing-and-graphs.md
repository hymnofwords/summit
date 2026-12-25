---
id: NET-04.01
title: "Forwarding vs routing, graphs and Autonomous Systems"
level: L1
hard: false
prereqs: ["NET-03.03 (forward)"]
cues: ["data plane", "control plane", "RIB", "FIB", "Autonomous System", "AS number", "IGP", "EGP", "ECMP", "hot potato routing"]
---

Routers perform two fundamentally different jobs that operate on vastly different timescales. Conflating them makes it hard to understand why a network can forward millions of packets per second yet still take seconds to heal after a fibre cut.

![Distance-vector versus link-state routing graph and longest-prefix match forwarding table](img/overview.svg)

### Control plane vs data plane

- **Data plane (forwarding):** Per-packet hardware work taking **nanoseconds**. A line card reads the destination IP from an arriving packet, performs longest-prefix match in its **FIB (Forwarding Information Base)**, decrements TTL, updates the checksum, rewrites the L2 MAC header, and pushes the packet to the egress port.
- **Control plane (routing):** Distributed software work taking **milliseconds to seconds**. Routers exchange messages (OSPF LSAs, BGP UPDATEs) to discover topology changes, compute optimal routes, populate the **RIB (Routing Information Base)**, and compile the winning entries down into the FIB.

This separation also explains **administrative distance (route preference)**: if one router learns `10.5.0.0/16` from both OSPF (default AD 110 on Cisco) and BGP (eBGP AD 20, iBGP AD 200), the router picks the most trustworthy source to install in the FIB.

### Two-level hierarchy: ASes, IGP and EGP

Running a single flat shortest-path algorithm across all billion-plus routers and hosts on Earth is impossible for two reasons:
1. **Scale:** Every link flap in a small town would trigger global recomputations.
2. **Autonomy:** Commercial ISPs, universities, and cloud providers refuse to reveal their internal network layouts and want independent control over **business policy** (for example, refusing to carry traffic between two competitors for free).

The internet therefore partitions into **Autonomous Systems (ASes)** — collections of routers under a single administrative entity, each identified by a 32-bit **ASN** (e.g., `AS15169`, `AS13335`). Routing splits into two tiers:

| Tier | Name | Goal | Protocols |
|---|---|---|---|
| **Intra-AS** | IGP (Interior Gateway Protocol) | Fast, low-cost reachability inside one organization | OSPF, IS-IS, RIP |
| **Inter-AS** | EGP (Exterior Gateway Protocol) | Policy-driven reachability between independent ASes | BGP-4 |

```text
   [  AS 100  ] --eBGP-- [  AS 200  ] --eBGP-- [  AS 300  ]
    (internal             (internal             (internal
     OSPF)                 IS-IS)                OSPF)
```

### Graph model, asymmetry and ECMP

Mathematically, an IGP models a network as a weighted directed graph $G = (V, E)$ where vertices are routers and edge weights $c(u, v) > 0$ represent link cost (typically inversely proportional to link bandwidth).

Two properties often surprise newcomers:
- **Asymmetric routing:** The path from `A` to `B` need not be the reverse of `B` to `A` — especially across AS boundaries, where **hot-potato routing** instructs each AS to hand off outbound traffic to a neighbor AS at the *nearest* exit point, minimizing its own backbone cost.
- **ECMP (Equal-Cost Multi-Path):** When multiple next hops tie with identical lowest cost, routers install *all* of them and hash each packet's **5-tuple** `(src IP, dst IP, proto, src port, dst port)` to spread flows across links **without reordering packets inside a single TCP flow**.

<details class="answer">
<summary>Check: Why does ECMP hash the 5-tuple rather than round-robinning individual packets across equal-cost links?</summary>

Packet-level round-robin sends consecutive packets of the same TCP flow down paths with slightly different delays. Packets arrive out of order, triggering spurious triple-duplicate ACKs and cutting TCP throughput. Hashing the 5-tuple pins every packet of a flow to one path while balancing many flows evenly.
</details>

---
id: NET-04.04
title: "BGP and inter-domain routing"
level: L3
hard: true
prereqs: ["NET-04.01"]
cues: ["BGP", "RFC 4271", "path vector", "eBGP", "iBGP", "AS_PATH", "LOCAL_PREF", "MED", "Gao-Rexford", "valley-free", "peering", "transit"]
---

**BGP-4 (Border Gateway Protocol, RFC 4271)** is the single routing protocol gluing roughly 75,000+ Autonomous Systems into the global internet. Unlike OSPF, BGP runs over **TCP port `179`** and is **not** a shortest-path protocol — it is a **path-vector policy protocol** shaped by economics, contracts, and trust boundaries.

### Path vector and loop prevention

Every BGP `UPDATE` message advertises a CIDR prefix alongside its path attributes — notably **`AS_PATH`**, the exact sequence of ASNs the advertisement traversed (e.g., `AS64501 AS3356 AS15169`).

Loop prevention is trivial and exact: **if a router sees its own ASN anywhere inside `AS_PATH`, it immediately rejects the route.** No count-to-infinity, no global topology map needed.

### eBGP vs iBGP

- **eBGP (External BGP):** Runs between routers in *different* ASes (usually directly connected). Prepends the sender's ASN to `AS_PATH` and rewrites `NEXT_HOP` to its own interface IP.
- **iBGP (Internal BGP):** Distributes externally learned routes to *all* routers inside the same AS. To prevent internal loops (since `AS_PATH` does not change within one AS!), **iBGP follows the split-horizon rule**: never re-advertise an iBGP-learned route to another iBGP peer. That requires either a **full mesh** of iBGP sessions, **Route Reflectors**, or **Confederations**.

### BGP best-path selection algorithm

When a router receives multiple valid routes for the *exact same prefix*, it runs a deterministic tie-breaking pipeline (simplified standard RFC 4271 order):

| Priority | Criterion | Direction / Meaning |
|---|---|---|
| 1 | Cisco `WEIGHT` (vendor-local) | Higher wins (never leaves the router) |
| 2 | **`LOCAL_PREF`** | Higher wins (AS-wide outbound policy; default 100) |
| 3 | Locally originated | Prefer self-originated routes |
| 4 | **`AS_PATH` length** | Shorter wins (operators can *prepend* own ASN to discourage inbound traffic) |
| 5 | `ORIGIN` code | `IGP (i)` < `EGP (e)` < `incomplete (?)` |
| 6 | **`MED`** (Multi-Exit Discriminator) | Lower wins (hint to neighboring AS on which entry link to pick) |
| 7 | Path type | Prefer `eBGP` over `iBGP` |
| 8 | IGP metric to `NEXT_HOP` | Lowest wins (**hot-potato routing**) |
| 9 | Lowest Router ID | Deterministic final tie-breaker |

Notice how policy dominates distance: an operator paying less for a transit link simply sets its `LOCAL_PREF` to `200`, beating a shorter `AS_PATH` with `LOCAL_PREF 100`.

### Economic relationships: Gao-Rexford valley-free routing

Two ASes interconnect in one of two primary commercial ways:
- **Provider–Customer (Transit):** The customer pays the provider to reach the entire internet.
- **Peer–Peer (Peering):** Two similar-sized ASes exchange traffic between *their own customers* for free (settlement-free).

To avoid paying to carry traffic between two non-customers, ASes enforce **Gao-Rexford export rules** (no "valley" where traffic rises from a peer/provider down into a customer and back out to another peer/provider):

| Learned from ↓ / Export to → | Customer | Peer | Provider |
|---|---|---|---|
| **Customer** | Yes | Yes | Yes |
| **Peer** | Yes | No | No |
| **Provider** | Yes | No | No |

And for **import preference**, ASes prefer `Customer` routes (revenue!) > `Peer` routes (free!) > `Provider` routes (costs money!).

> [!booknote] Why the internet is only *mostly* connected
> Because ASes hide internal costs and enforce local policies, BGP is mathematically *not* guaranteed to converge under arbitrary conflicting policies (the **Stable Paths Problem**, Griffin–Shepherd–Wilfong). Following Gao-Rexford customer-cone hierarchy guarantees convergence and keeps the global routing table stable.

<details class="answer">
<summary>Check: Router R receives prefix `198.51.100.0/24` via Path 1 (`LOCAL_PREF=100, AS_PATH="701 15169"`) and Path 2 (`LOCAL_PREF=150, AS_PATH="3356 2914 174 15169"`). Which does R choose?</summary>

R chooses **Path 2**. Even though its `AS_PATH` is twice as long (4 hops vs 2), BGP checks `LOCAL_PREF` *before* `AS_PATH`, and `150 > 100`.
</details>

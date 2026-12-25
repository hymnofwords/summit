## The 60-second version

**Forwarding** moves a single packet from an input port to an output port in nanoseconds using a local table. **Routing** is the slower control-plane process that computes those tables across a graph of routers and independent networks (**Autonomous Systems, ASes**) ([[NET-04.01]]).

- **Distance vector (RIP)** applies distributed **Bellman-Ford**: each router shares its distance table with direct neighbors, suffers **count-to-infinity** on link failures, and caps hop counts at 15 ([[NET-04.02]]).
- **Link state (OSPF)** floods link costs to *every* router in an area so each builds an identical topology map (LSDB) and runs **Dijkstra's shortest-path algorithm** locally for fast, loop-free convergence ([[NET-04.03]]).
- **Path vector (BGP)** connects separate ASes across the global internet. Instead of minimizing hops, it enforces **economic and security policies** using attributes like `LOCAL_PREF`, `AS_PATH`, and `MED`, while preventing loops by dropping any route containing its own ASN ([[NET-04.04]]).
- **Failures and defenses:** Because BGP originally trusted every advertisement, **prefix hijacks** and **route leaks** happen; **RPKI/ROV** cryptographically binds prefixes to authorized origin ASNs. The same BGP machinery also powers **anycast** for global CDNs and DNS roots ([[NET-04.05]]).

## Use this when

**Packets bounce back and forth between two routers until TTL expires.** You have a transient or persistent routing loop (often from static-route mistakes or slow distance-vector convergence) ([[NET-04.02]], [[NET-04.05]]).

**Traffic takes an absurdly long detour or drops after a peering change.** Inspect BGP `LOCAL_PREF`, `AS_PATH`, and route-map policies on both sides of the AS boundary ([[NET-04.04]]).

**Choosing an internal routing protocol for an office or data centre.** Pick OSPF (or IS-IS) for fast convergence and arbitrary graph scale; never deploy RIP on modern networks ([[NET-04.03]]).

**Designing resilient global entry points for DNS or a CDN.** Anycast advertises the same prefix from multiple sites so BGP naturally steers users to the topologically closest one ([[NET-04.05]]).

**Not this topic:** bit-level longest-prefix matching in tries and TCAMs is in [[NET-03.03]]; the graph theory behind Dijkstra and Bellman-Ford is in [[GR-06]].

### Two signs point different ways

A routing table sends all of 10.0.0.0/8 east and 10.2.0.0/16 west. A packet for 10.2.3.4 matches both. Which direction wins?

The second entry fixes sixteen leading bits and the first fixes only eight. The longer match gives a more specific direction, so the packet goes west. Change the destination to 10.3.3.4 and the western entry drops out. A broad route can handle a whole region while one smaller area gets an exception.

## When you're stuck on a problem like this

Separate control-plane convergence bugs from data-plane forwarding bugs.

1. **Trace forward *and* reverse paths.** Internet routing is frequently **asymmetric**; `traceroute` only shows the outbound hops ([[NET-04.01]]).
2. **Verify neighbor adjacency.** In OSPF, mismatched subnet masks, area IDs, MTU, or timers prevent `FULL` adjacency. In BGP, check TCP port `179`, ASN numbers, and MD5 authentication ([[NET-04.03]], [[NET-04.04]]).
3. **Check route redistribution and LPM.** An attacker or typo advertising a `/24` inside someone else's `/16` captures all traffic immediately under longest prefix match ([[NET-04.05]]).
4. **Inspect the RIB vs FIB.** A route sitting in the control-plane RIB may not be installed in the hardware FIB if its `NEXT_HOP` is unreachable or TCAM is full ([[NET-04.01]], [[NET-04.04]]).
5. **Confirm BGP decision tie-breakers.** Remember `LOCAL_PREF` beats `AS_PATH`, which beats `MED` — a short `AS_PATH` will *not* override a higher `LOCAL_PREF` ([[NET-04.04]]).

### Three small cases

**An OSPF router is stuck in `EXSTART`/`EXCHANGE`.** The two neighbors have different interface MTUs (e.g., 1500 vs 9000). Database Description packets fail validation and adjacency never completes. Align interface MTUs.

**Adding a backup ISP causes all outbound traffic to shift unexpectedly.** The backup peer sent more-specific `/24`s while the primary sent an aggregate `/22`, OR its routes received a higher default `LOCAL_PREF`. Filter or set `LOCAL_PREF` explicitly.

**Users in Europe suddenly lose access to a major site for 20 minutes.** A third-party AS accidentally leaked or hijacked a `/24` prefix; distant routers prefer the longer prefix until operators withdraw the announcement or RPKI ROV drops it.

### Protocol comparison

| Property | RIPv2 | OSPFv2 | BGP-4 |
|---|---|---|---|
| Paradigm | Distance vector | Link state | Path vector |
| Core algorithm | Bellman-Ford | Dijkstra SPF | Policy best-path |
| Scope | Small IGP | Enterprise/ISP IGP | Global EGP (inter-AS) |
| Metric | Hop count (max 15) | Cost (`ref_bw / bw`) | Attributes + policy |
| Transport | UDP 520 | IP proto 89 | TCP 179 |
| Convergence | Slow (periodic 30 s) | Fast (flood + SPF) | Seconds to minutes |

## Cheat card

- **Control plane vs data plane:** RIB (software routes) computes the FIB (fast forwarding table).
- **Bellman-Ford:** $D_x(y) = \min_v \{ c(x,v) + D_v(y) \}$.
- **Count-to-infinity mitigations:** Split horizon, poison reverse, route poisoning (metric 16 = infinity), hold-down timers.
- **OSPF Area 0:** Backbone area; every non-backbone area must connect to Area 0 through an ABR.
- **OSPF states:** `Down → Init → 2-Way → ExStart → Exchange → Loading → Full`.
- **BGP best-path order (simplified):**
  1. Highest `LOCAL_PREF` (local policy, iBGP)
  2. Shortest `AS_PATH`
  3. Lowest origin type (`IGP < EGP < incomplete`)
  4. Lowest `MED` (same neighbor AS)
  5. Prefer eBGP over iBGP
  6. Lowest IGP cost to `NEXT_HOP`
  7. Lowest router ID
- **Gao-Rexford valley-free rule:** Export customer routes to everyone; export peer/provider routes *only* to customers.
- **RPKI states:** `Valid` (matches ROA), `Invalid` (wrong ASN or too specific — drop), `Unknown` (no ROA).

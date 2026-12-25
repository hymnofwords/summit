---
id: NET-04.03
title: "Link-state routing and OSPF"
level: L2
hard: false
prereqs: ["NET-04.01"]
cues: ["link state", "OSPF", "RFC 2328", "LSA", "LSDB", "Dijkstra", "SPF", "Area 0", "ABR", "DR", "BDR"]
---

Instead of passing secondhand distance rumors, **link-state** protocols give every router an **exact, identical map** of the network topology. Once every router holds the same graph, each independently computes its own shortest-path tree using **Dijkstra's algorithm** ([[GR-06]]).

### Flooding and the LSDB

Every link-state router executes four steps:
1. **Discover neighbors** via lightweight `Hello` packets sent periodically (default 10 s on broadcast Ethernet).
2. **Build a Link-State Advertisement (LSA)** listing its directly attached neighbors, link types, and link costs.
3. **Reliable flooding:** Flood every new or updated LSA (stamped with a sequence number to suppress duplicates and loops) to all routers in the area. Every router stores all current LSAs in its **LSDB (Link-State Database)**.
4. **Run SPF (Dijkstra):** Whenever the LSDB changes, compute shortest paths from *self* to every destination and install only the **first next hop** into the forwarding table.

**OSPFv2 (Open Shortest Path First, RFC 2328)** runs directly atop IP using **Protocol number `89`** (no TCP/UDP) and multicast groups `224.0.0.5` (AllSPFRouters) and `224.0.0.6` (AllDRouters). By default, link cost is:

$$\text{cost} = \frac{\text{Reference Bandwidth}}{\text{Interface Bandwidth}}$$

With the legacy 100 Mbps default reference, 100M, 1G, and 10G links all round down to cost `1`! Operators routinely raise the reference bandwidth (e.g., to `100 Gbps` or `1 Tbps`) so OSPF prefers faster links.

### Worked Dijkstra trace

From router `u` in the graph with edges `(u,v)=2`, `(u,w)=5`, `(u,x)=1`, `(x,v)=2`, `(x,y)=1`, `(v,w)=3`, `(y,w)=1`, `(y,z)=2`:

| Step | Settled set `N'` | `D(v), pred` | `D(w), pred` | `D(x), pred` | `D(y), pred` | `D(z), pred` |
|---|---|---|---|---|---|---|
| 0 | `{u}` | `2, u` | `5, u` | **`1, u`** | `∞` | `∞` |
| 1 | `{u, x}` | **`2, u`** | `5, u` | `1, u` | `2, x` | `∞` |
| 2 | `{u, x, v}` | `2, u` | `5, u` (via `v`: `2+3=5`) | `1, u` | **`2, x`** | `∞` |
| 3 | `{u, x, v, y}` | `2, u` | **`3, y`** | `1, u` | `2, x` | `4, y` |
| 4 | `{u, x, v, y, w}` | `2, u` | `3, y` | `1, u` | `2, x` | **`4, y`** |
| 5 | `{u, x, v, y, w, z}` | `2, u` | `3, y` | `1, u` | `2, x` | `4, y` |

So to reach `w` (cost 3) and `z` (cost 4), router `u` forwards to next hop **`x`**. Complexity with a binary heap is $O((V + E) \log V)$.

### Scaling OSPF: areas and DR/BDR

Running global flooding and Dijkstra across thousands of routers wastes CPU and memory. OSPF scales via two optimizations:
1. **Hierarchical areas:** Large networks split into **Areas**. Area 0 is the **backbone**; every other area connects to Area 0 through an **ABR (Area Border Router)**, which summarizes prefixes across area boundaries and isolates SPF recalculations inside one area.
2. **DR and BDR on broadcast LANs:** On a shared Ethernet segment with $n$ routers, forming full-mesh adjacencies requires $\binom{n}{2} = O(n^2)$ pairings. Instead, routers elect one **Designated Router (DR)** and one **Backup DR (BDR)**; all other routers (`DROTHER`) form adjacencies *only* with the DR and BDR, reducing pairings to $O(n)$.

> [!why] Why OSPF still beats RIP on failure recovery
> When a link snaps, the adjacent router floods a single updated LSA across the area immediately, and every router recomputes Dijkstra on the *exact* same post-failure graph — zero count-to-infinity! Brief micro-loops can occur only during the few milliseconds while different routers finish updating their FIBs.

### OSPF neighbor states

Two neighbors progress through seven states before sharing full routes:
`Down` → `Init` (hello seen) → `2-Way` (bidirectional; DR/BDR elected here) → `ExStart` (master/slave + MTU check) → `Exchange` (DBD summary swap) → `Loading` (LSR/LSU fetch missing LSAs) → `Full` (LSDBs synchronized).

<details class="answer">
<summary>Check: On an Ethernet LAN with 20 OSPF routers, how many full adjacencies exist with DR/BDR versus a full mesh?</summary>

A full mesh requires $\frac{20 \times 19}{2} = 190$ adjacencies. With a DR and BDR, the 18 `DROTHER` routers each peer with both the DR and BDR (36 adjacencies), plus 1 adjacency between DR and BDR — **37 total**.
</details>

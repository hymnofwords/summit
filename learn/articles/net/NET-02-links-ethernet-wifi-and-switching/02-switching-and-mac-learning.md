---
id: NET-02.02
title: "Switching, MAC learning and spanning tree"
level: L2
hard: false
prereqs: ["NET-02.01"]
cues: ["Ethernet switch", "MAC learning", "CAM table", "flooding", "broadcast domain", "collision domain", "STP", "RSTP", "BPDU", "broadcast storm"]
---

Early Ethernet connected hosts to a single coaxial cable or a **repeater hub** that blindly echoed every electrical bit out of every other port. Modern LANs use **switches** — multi-port bridges that forward frames selectively in hardware ASICs using a **CAM (Content-Addressable Memory) table**.

### How a learning switch works

A switch needs zero manual configuration to route frames within a LAN. Whenever a frame arrives on port `p` with source MAC `S` and destination MAC `D`, the switch performs two actions:

1. **Learn:** Record `(S -> port p, timestamp = now)` in its MAC forwarding table. If `S` was previously seen on another port, overwrite it (supporting mobile devices and VM migrations).
2. **Forward or flood:**
   - If `D` is broadcast (`ff:ff:ff:ff:ff:ff`) or an unknown multicast, **flood** the frame out of all ports in the same VLAN *except* `p`.
   - If `D` is present in the table on port `q`:
     - If `q == p`, **filter (drop)** the frame — the destination already shares that segment.
     - Otherwise, **forward** the frame solely out of port `q`.
   - If `D` is unknown unicast, **flood** out of all ports in the same VLAN except `p`.

Entries **age out** after a timeout (typically **300 seconds**) so disconnected hosts do not permanently occupy table slots or break traffic if moved behind another switch.

```python
class LearningSwitch:
    def __init__(self, ports, age_seconds=300):
        self.ports = set(ports)
        self.age = age_seconds
        self.table = {}  # mac -> (port, last_seen)

    def handle_frame(self, in_port, src_mac, dst_mac, now):
        # Expire stale entries
        self.table = {m: v for m, v in self.table.items() if now - v[1] < self.age}
        # 1. Learn source MAC
        self.table[src_mac] = (in_port, now)
        # 2. Decide output ports
        if dst_mac == "ff:ff:ff:ff:ff:ff":
            return sorted(self.ports - {in_port})
        if dst_mac in self.table:
            out_port, _ = self.table[dst_mac]
            return [] if out_port == in_port else [out_port]
        return sorted(self.ports - {in_port})
```

### Worked trace of MAC table learning

Assume a 4-port switch starts with an empty table and hosts `A` (port 1), `B` (port 2), `C` (port 3), `D` (port 4).

| Step | Incoming frame | Learned entry | Action |
|---|---|---|---|
| 1 | `A -> B` on port 1 | `A -> 1` | Unknown dst `B`; flood to ports 2, 3, 4 |
| 2 | `B -> A` on port 2 | `B -> 2` | Known dst `A` on port 1; forward to port 1 only |
| 3 | `A -> B` on port 1 | `A -> 1` (refresh) | Known dst `B` on port 2; forward to port 2 only |
| 4 | `C -> ff:ff...` on port 3 | `C -> 3` | Broadcast; flood to ports 1, 2, 4 |

Because switches buffer frames internally and isolate each port, **every switch port is its own collision domain**, allowing simultaneous full-duplex transfers (e.g., `A <-> B` while `C <-> D`). However, switches still flood broadcasts across all ports in a VLAN, so **an entire VLAN forms one broadcast domain**. Only a router (or a different VLAN) stops broadcasts.

| Device | Layer | Collision domains (N ports) | Broadcast domains (N ports) |
|---|---|---|---|
| Hub / Repeater | L1 | 1 | 1 |
| Switch (single VLAN) | L2 | N | 1 |
| Switch (V VLANs) | L2 | N | V |
| Router | L3 | N | N |

### Why loops kill Ethernet: broadcast storms

Unlike IP headers, Ethernet frames have **no TTL (Time to Live)** field. If two switches are wired with two parallel links for redundancy, a single broadcast frame enters Switch 1, floods out both links to Switch 2, gets flooded back out the other link to Switch 1, and circulates forever. Within milliseconds, line-rate copies saturate every port and CPU — a **broadcast storm**. Worse, the same frame arrives from conflicting ports, causing **MAC table thrashing** where entries flap constantly.

### Spanning Tree Protocol (STP) and RSTP

**STP (IEEE 802.1D)** eliminates loops automatically by turning an arbitrary switch graph into a single **loop-free spanning tree**, keeping redundant links standing by for failover. Switches exchange **BPDUs (Bridge Protocol Data Units)** every 2 seconds advertising `(Root Bridge ID, Path Cost to Root, Sender Bridge ID, Port ID)`.

1. **Elect one Root Bridge:** Every switch initially claims to be root. The switch with the lowest **Bridge ID** (`16-bit priority`, default `32768`, concatenated with its `48-bit MAC`) wins.
2. **Pick one Root Port (RP) per non-root switch:** The port with the lowest cumulative path cost to the root (ties broken by lowest sender Bridge ID, then lowest sender Port ID).
3. **Pick one Designated Port (DP) per LAN segment:** On each link between switches, the port offering the lowest path cost to the root forwards traffic.
4. **Block all remaining ports:** Any port that is neither RP nor DP enters the **Blocking** state — it drops user frames while continuing to listen for BPDUs.

> [!why] Why RSTP replaced classic STP
> Original 802.1D took **30–50 seconds** to converge after a link failure (20 s Max Age + 15 s Listening + 15 s Learning) to avoid temporary loops. **Rapid STP (IEEE 802.1w)** uses direct neighbor proposal/agreement handshakes and marks edge host ports (`PortFast`), cutting recovery time to **under 1 second**. Modern data centres often go further by using layer-3 routed Clos fabrics (see [[NET-04.01]]) or link aggregation (LACP 802.3ad) so *all* redundant links carry traffic simultaneously.

<details class="answer">
<summary>Check: Switch X (priority 32768, MAC `00:11`) connects to Switch Y (priority 4096, MAC `00:22`). Which becomes Root Bridge?</summary>

Switch **Y** becomes Root Bridge because STP compares the priority field first, and `4096 < 32768`. Administrators intentionally lower the priority on core switches so traffic does not flow through an old edge switch that happens to have the lowest MAC address.
</details>

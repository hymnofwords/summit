---
id: NET-02.01
title: "Frames, MAC addresses and Ethernet II"
level: L1
hard: false
prereqs: ["NET-01"]
cues: ["Ethernet frame format", "MAC address", "EtherType", "MTU", "jumbo frame", "802.1Q VLAN", "ARP", "FCS"]
---

Every IP packet rides inside a link-layer **frame** to cross a single cable, optical fibre, or radio link. On wired local networks, that frame format is almost universally **Ethernet II** (defined alongside IEEE 802.3). Understanding the exact bytes of an Ethernet frame clarifies why switches never inspect IP addresses, why VLANs work, and why the internet's classic **MTU** is 1500 bytes.

![Ethernet II frame layout showing Preamble, Destination MAC, Source MAC, EtherType, Payload, and FCS alongside switch MAC learning](img/overview.svg)

### Anatomy of an Ethernet II frame

On the wire, the physical layer precedes each frame with a 7-byte preamble (`10101010` alternating bits for clock synchronization) and a 1-byte Start Frame Delimiter (`10101011`). Those 8 bytes are stripped before software ever sees the frame. What remains is the Ethernet II frame:

```text
+------------+------------+-----------+-------------------------+-----------+
| Dst MAC    | Src MAC    | EtherType | Payload (IP / ARP / ..) | FCS (CRC) |
| 6 bytes    | 6 bytes    | 2 bytes   | 46 .. 1500 bytes        | 4 bytes   |
+------------+------------+-----------+-------------------------+-----------+
```

Between consecutive frames the sender stays silent for an **Interframe Gap (IFG)** of 12 byte-times (96 bit-times), giving receivers time to finish processing one frame before the next starts.

| Field | Bytes | Purpose |
|---|---|---|
| Destination MAC | 6 | Hardware address of the next hop (or broadcast/multicast group) |
| Source MAC | 6 | Hardware address of the interface that transmitted this frame |
| EtherType | 2 | Protocol carried inside the payload (`>= 0x0600`) |
| Payload | 46–1500 | Upper-layer PDU; padded with zero bytes if shorter than 46 bytes |
| FCS | 4 | IEEE 802.3 CRC-32 computed over Destination MAC through Payload |

The **EtherType** field performs link-layer demultiplexing. Common values include:

- `0x0800`: IPv4
- `0x0806`: Address Resolution Protocol (ARP)
- `0x8100`: IEEE 802.1Q VLAN tag (followed by a nested 2-byte inner EtherType)
- `0x86DD`: IPv6
- `0x8847`: MPLS unicast

In the older IEEE 802.3 raw format, bytes 12–13 held a **length** field (`<= 1500`, i.e., `0x05DC`). Ethernet II reuses the same field for EtherType by requiring all EtherType values to be at least `0x0600` (1536), so receivers unambiguously distinguish both formats from that single 16-bit integer.

> [!watch] Minimum frame size and wire overhead
> Including the 14-byte header and 4-byte FCS, the minimum legal Ethernet frame is $6 + 6 + 2 + 46 + 4 = 64$ bytes, and the standard maximum is $1518$ bytes ($1522$ with an 802.1Q tag). Total physical-layer framing overhead per packet is $8\text{ (preamble+SFD)} + 14 + 4 + 12\text{ (IFG)} = 38$ bytes! For a 64-byte frame carrying a tiny TCP ACK, over a third of the link's wire time is spent on framing rather than payload.

### MAC addresses and addressing modes

A **MAC (Media Access Control) address** is a 48-bit flat identifier usually written as six colon-separated hex octets, such as `3c:22:fb:a1:04:9e`. Unlike IP addresses, MAC addresses carry no network hierarchy — moving a laptop from London to Tokyo does not change its burned-in address.

The IEEE splits a 48-bit address into two halves:
- The upper 24 bits form the **OUI (Organizationally Unique Identifier)** assigned to the hardware vendor.
- The lower 24 bits are assigned uniquely by that vendor.

Two special bits in the **very first byte** (transmitted least-significant bit first on Ethernet) control addressing behavior:
1. **I/G bit (bit 0, mask `0x01`):** `0` means unicast (one station); `1` means multicast/group.
2. **U/L bit (bit 1, mask `0x02`):** `0` means globally unique (IEEE-administered); `1` means locally administered (used by VMs, containers, and OS MAC randomization).

The all-ones address `ff:ff:ff:ff:ff:ff` is the **layer-2 broadcast address**: every interface on the LAN receives and processes it.

### VLAN tagging with IEEE 802.1Q

Large campuses rarely want thousands of machines sharing a single broadcast domain. **IEEE 802.1Q** partitions one physical switch fabric into multiple isolated **Virtual LANs (VLANs)** by inserting a 4-byte tag between the Source MAC and the original EtherType:

```text
+---------+---------+----------------+-----------+---------+-----+
| Dst MAC | Src MAC | TPID = 0x8100  | TCI (2 B) | Type    | ... |
| 6 B     | 6 B     | 2 B            | PCP|DEI|V | 2 B     |     |
+---------+---------+----------------+-----------+---------+-----+
```

The 16-bit **Tag Control Information (TCI)** packs three fields:
- **PCP (3 bits):** Priority Code Point (0–7) for layer-2 QoS.
- **DEI (1 bit):** Drop Eligible Indicator during congestion.
- **VID (12 bits):** VLAN Identifier (`1`–`4094`; `0` and `4095` are reserved).

Ports connecting to end devices are usually **access ports** (untagged), while links carrying multiple VLANs between switches or routers are **trunk ports** (tagged).

### Maximum Transmission Unit and jumbo frames

The **MTU** is the largest network-layer payload a link accepts without fragmentation — **1500 bytes** on standard Ethernet. When a frame crosses a tunnel (such as VXLAN adding 50 bytes or WireGuard adding 60 bytes), the inner IP MTU must shrink or the outer link must support **jumbo frames** (commonly a 9000-byte payload). Jumbo frames cut per-packet CPU and interrupt overhead inside data centres by up to $6\times$, though every switch and NIC along the path must agree on the MTU or frames are silently dropped.

<details class="answer">
<summary>Check: At 10 Gbps, what is the maximum frame rate for minimum-sized 64-byte Ethernet frames?</summary>

Each 64-byte frame occupies $64 + 8\text{ (preamble/SFD)} + 12\text{ (IFG)} = 84$ bytes $= 672$ bits on the wire. Dividing $10^{10}\text{ bit/s} \div 672\text{ bits/frame} \approx 14{,}880{,}952$ frames per second (about 14.88 Mpps). By contrast, 1518-byte frames consume $1538 \times 8 = 12{,}304$ bits, yielding only $\approx 812{,}744$ frames per second.
</details>

### Worked hop-by-hop MAC rewrite

Suppose host `A` (`10.0.0.10`, MAC `aa:aa`) sends an IP packet to server `S` (`198.51.100.20`, MAC `ss:ss`) across router `R` (LAN interface `rr:01`, WAN interface `rr:02`).

| Hop | Outer Dst MAC | Outer Src MAC | Inner Src IP | Inner Dst IP |
|---|---|---|---|---|
| `A` → `R` | `rr:01` | `aa:aa` | `10.0.0.10` | `198.51.100.20` |
| `R` → `S` | `ss:ss` | `rr:02` | `10.0.0.10` | `198.51.100.20` |

`A` uses **ARP** (for IPv4; see [[NET-03.04]]) to discover `rr:01` — *not* `ss:ss` — because `S` is on a remote subnet. The IP addresses stay constant across hops; the MAC addresses change at every router.

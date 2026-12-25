---
id: NET-03.02
title: "CIDR, subnet math and VLSM"
level: L1
hard: false
prereqs: ["NET-03.01"]
cues: ["CIDR", "subnet mask", "VLSM", "supernetting", "network address", "broadcast address", "usable hosts", "RFC 1918", "classful addressing"]
---

Early IPv4 divided addresses into rigid **Class A (`/8`)**, **Class B (`/16`)**, and **Class C (`/24`)** blocks. A company needing 500 addresses had to waste an entire `/16` (65,536 addresses), accelerating IPv4 exhaustion and exploding global router tables. **CIDR (Classless Inter-Domain Routing, RFC 4632)** replaced fixed classes with variable-length prefix notation.

### Reading a CIDR prefix

A CIDR block `A.B.C.D/p` declares that the **first $p$ bits** identify the network and the remaining **$32 - p$ bits** identify hosts within that network.

- **Network address:** Set all host bits to `0` (`ip & mask`).
- **Directed broadcast address:** Set all host bits to `1` (`ip | ~mask`).
- **Total addresses:** $2^{32 - p}$.
- **Usable host addresses:** $2^{32 - p} - 2$ (reserving network and broadcast), *except* on `/31` point-to-point links (RFC 3021, 2 usable hosts) and `/32` host routes (1 address).

```python
import ipaddress

net = ipaddress.ip_network("198.51.100.130/26", strict=False)
print("Network:  ", net.network_address)    # 198.51.100.128
print("Broadcast:", net.broadcast_address)  # 198.51.100.191
print("Netmask:  ", net.netmask)            # 255.255.255.192
print("Usable:   ", net.num_addresses - 2)  # 62
```

Notice the **alignment rule**: a `/p` block always starts on a multiple of its size in the changing octet! For `/26`, the block size is $2^{32 - 26} = 64$, so valid fourth octets are `0, 64, 128, 192`. Writing `198.51.100.130/26` refers to the host `.130` inside the subnet `198.51.100.128/26`.

### Mental arithmetic shortcut for any prefix

Find the **interesting octet** where the prefix boundary falls:
1. Subtract `p` from the next multiple of 8 (`8, 16, 24, 32`) to get host bits $h$ in that octet.
2. Block size $= 2^h$.
3. Subnet mask value in that octet $= 256 - 2^h$.
4. Network address = round the octet *down* to the nearest multiple of $2^h$.

**Example:** `172.16.73.200/20`.
Boundary is in the **3rd octet** (between 16 and 24).
$h = 24 - 20 = 4 \implies \text{block size} = 2^4 = 16$.
Mask in 3rd octet $= 256 - 16 = 240$, so mask is `255.255.240.0`.
Multiples of 16: `0, 16, 32, 48, 64, 80...` → `73` falls in `[64, 79]`.
- Network: `172.16.64.0`
- Broadcast: `172.16.79.255`
- Usable hosts: `172.16.64.1` through `172.16.79.254` ($2^{12} - 2 = 4094$ hosts).

### Variable-Length Subnet Masking (VLSM)

When carving a single allocated block into departments of different sizes, **always allocate largest subnets first** so every smaller block aligns naturally with zero fragmentation holes.

**Worked allocation:** Subdivide `10.10.0.0/23` (512 addresses: `10.10.0.0`–`10.10.1.255`) for:
- Engineering: 200 hosts → needs $2^8 - 2 = 254 \implies$ `/24`
- Sales: 50 hosts → needs $2^6 - 2 = 62 \implies$ `/26`
- Ops: 20 hosts → needs $2^5 - 2 = 30 \implies$ `/27`
- WAN link A: 2 hosts → needs `/30` (4 addresses, or `/31` per RFC 3021)

| Subnet | Size | CIDR | First usable | Last usable | Broadcast |
|---|---|---|---|---|---|
| Engineering | 256 | `10.10.0.0/24` | `10.10.0.1` | `10.10.0.254` | `10.10.0.255` |
| Sales | 64 | `10.10.1.0/26` | `10.10.1.1` | `10.10.1.62` | `10.10.1.63` |
| Ops | 32 | `10.10.1.64/27` | `10.10.1.65` | `10.10.1.94` | `10.10.1.95` |
| WAN link A | 4 | `10.10.1.96/30` | `10.10.1.97` | `10.10.1.98` | `10.10.1.99` |
| *Unallocated* | 156 | `10.10.1.100–255` | — | — | — |

The remaining space (`10.10.1.128/25` plus `10.10.1.100/30`–`10.10.1.124/30`) stays cleanly aligned for future growth.

### Route aggregation (supernetting)

CIDR works in reverse too: contiguous aligned networks can be collapsed into a single advertised route. Four adjacent `/24` blocks:
`203.0.112.0/24`, `203.0.113.0/24`, `203.0.114.0/24`, `203.0.115.0/24`.
Check the 3rd octet in binary:
- `112 = 011100 00`
- `113 = 011100 01`
- `114 = 011100 10`
- `115 = 011100 11`

They share the first 22 bits (`16 + 6`), so routers summarize all four into **`203.0.112.0/22`**. Note that `113–116` could *not* be summarized into a single `/22` because `116` flips the 6th bit (`01110100`).

<details class="answer">
<summary>Check: Can `10.0.1.0/24` and `10.0.2.0/24` be aggregated into one `/23`?</summary>

No. `1` is `00000001` and `2` is `00000010` — they differ in bit 23 (the second-to-last bit of the 3rd octet). Their smallest common supernet is `10.0.0.0/22`, which also includes `.0` and `.3`.
</details>

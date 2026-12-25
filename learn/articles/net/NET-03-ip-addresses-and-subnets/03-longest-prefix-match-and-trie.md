---
id: NET-03.03
title: "Longest prefix match and forwarding tries"
level: L2
hard: true
prereqs: ["NET-03.02"]
cues: ["longest prefix match", "LPM", "forwarding table", "FIB", "trie", "radix trie", "TCAM", "default route"]
---

With CIDR, routing table prefixes can **overlap** arbitrarily. A corporate edge router might simultaneously hold:

- `0.0.0.0/0` → ISP gateway `A` (the default route)
- `10.0.0.0/8` → Core router `B`
- `10.42.0.0/16` → Data centre `C`
- `10.42.7.0/24` → Lab router `D`
- `10.42.7.12/32` → Direct interface `eth2`

For destination IP `10.42.7.99`, **four** entries match (`/0`, `/8`, `/16`, and `/24`). Which one does the router choose?

### The Longest Prefix Match (LPM) rule

Every IP router selects the matching prefix with the **largest prefix length** (most specific mask). Here, `10.42.7.0/24` (length 24) beats `/16`, `/8`, and `/0`, so the packet leaves toward Lab router `D`. If `10.42.7.12` arrives, the `/32` host route beats `/24`.

Why is LPM essential for scalable routing? It enables **exception-based aggregation**: an ISP advertises one `/16` aggregate instead of 256 `/24`s, while a single multi-homed customer inside that block advertises only its `/24` exception. Traffic naturally defaults to the aggregate and peels off toward the exception where appropriate.

### Binary trie lookup

Hash tables excel at exact lookups (`O(1)`), not variable-length prefix matching — unless you probe up to 32 separate hash tables (one per possible mask length). Instead, software routers store prefixes in a **binary trie** (depth ≤ 32 for IPv4, ≤ 128 for IPv6). Each bit branches left (`0`) or right (`1`), and nodes representing complete routes store a `next_hop`.

To find the longest matching prefix, walk bits of the destination IP from MSB to LSB, **remembering the deepest `next_hop` seen along the path** (never stopping at the first match!).

```python
class PrefixTrie:
    def __init__(self):
        self.root = [None, None, None]  # [child0, child1, next_hop]

    def insert(self, ip_int: int, prefix_len: int, next_hop: str):
        node = self.root
        for shift in range(31, 31 - prefix_len, -1):
            bit = (ip_int >> shift) & 1
            if node[bit] is None:
                node[bit] = [None, None, None]
            node = node[bit]
        node[2] = next_hop

    def lookup(self, ip_int: int):
        node = self.root
        best = node[2]  # captures 0.0.0.0/0 if installed
        for shift in range(31, -1, -1):
            bit = (ip_int >> shift) & 1
            node = node[bit]
            if node is None:
                break
            if node[2] is not None:
                best = node[2]
        return best
```

Time complexity per packet is $O(W)$ where $W = 32$ (IPv4) or $128$ (IPv6), completely independent of the number of routes $N$ (a modern internet DFZ holds ~1 million IPv4 routes!).

### Multi-bit tries and path compression

Walking 1 bit at a time requires up to 32 dependent memory reads — far too slow at 100 Gbps. Software FIBs (like Linux's **LC-trie / fib_trie**) apply two optimizations:
1. **Path compression (radix / Patricia trie):** Collapse chains of single-child nodes into one skip edge.
2. **Multi-bit stride (e.g., DIR-24-8):** Read 24 bits at once in a single flat array of $2^{24} = 16{,}777{,}216$ entries (~32 MB), resolving **99%+ of internet routes in one memory access**; only prefixes longer than `/24` chain into a tiny secondary 256-entry (`/8`) table.

### Hardware acceleration with TCAM

Carrier routers and top-of-rack switches push **billions of packets per second** using **TCAM (Ternary Content-Addressable Memory)**. Regular RAM takes an address and returns data; TCAM stores three states per bit (`0`, `1`, or `X` = don't care) and **compares the destination IP against *all* rules simultaneously in one clock cycle**.

By sorting entries in TCAM in strictly descending order of prefix length (`/32` down to `/0`), a **priority encoder** instantly returns the first (longest) match in constant deterministic latency. The trade-off: TCAM is expensive, small (tens to hundreds of thousands of entries on switch chips), and power-hungry because every bit cell fires every lookup.

> [!why] Why host routes break naive black-hole routing
> Suppose you want to block traffic to a malicious subnet `203.0.113.0/24` with a black-hole (`null`) route, yet `203.0.113.42/32` already exists in the table. Under LPM, traffic to `.42` *still matches the `/32`* and bypasses the `/24` block! Always verify more-specific prefixes when enforcing route filters.

<details class="answer">
<summary>Check: Given routes `0.0.0.0/0 -> A`, `192.168.0.0/16 -> B`, and `192.168.128.0/17 -> C`, where does `192.168.130.5` go?</summary>

Check `130` in binary: `10000010`. Its leading bit is `1`, matching `192.168.128.0/17` (`128` = `10000000`). All three routes match, so LPM picks the longest prefix `/17` → **`C`**.
</details>

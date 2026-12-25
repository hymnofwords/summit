---
id: NET-07.02
title: "Record types, zones and caching"
level: L1
hard: false
prereqs: ["NET-07.01"]
cues: ["DNS record types", "A", "AAAA", "CNAME", "MX", "TXT", "SOA", "PTR", "SRV", "CAA", "TTL", "negative caching", "CNAME flattening"]
---

Every entry in a DNS zone file is a **Resource Record (RR)** with five parts: `name  TTL  class (IN)  type  rdata`.

### Essential DNS record types

| Type | Purpose | Example `rdata` |
|---|---|---|
| `A` | Maps name to 32-bit IPv4 address | `93.184.216.34` |
| `AAAA` | Maps name to 128-bit IPv6 address | `2606:2800:220:1:248:1893:25c8:1946` |
| `CNAME` | Canonical alias pointing to another hostname | `cdn.example.net.` |
| `NS` | Delegates a zone to authoritative nameserver | `ns1.example.com.` |
| `MX` | Mail server + preference (lower = tried first) | `10 mail1.example.com.` |
| `TXT` | Arbitrary text (SPF, DKIM, DMARC, domain proof) | `"v=spf1 include:_spf.google.com ~all"` |
| `SOA` | Start of Authority (primary NS, admin, serial, timers) | `ns1. hostmaster. 2026122501 7200 900 1209600 300` |
| `PTR` | Reverse lookup (`4.3.2.1.in-addr.arpa.` → hostname) | `dns.example.org.` |
| `SRV` | Service host, port, priority, weight | `10 5 5060 sip.example.com.` |
| `CAA` | Lists Certificate Authorities allowed to issue TLS certs | `0 issue "letsencrypt.org"` |

### The `CNAME` apex rule and flattening

RFC 1034 strictly forbids a **`CNAME`** from coexisting with *any* other record type at the same name. Because the **zone apex** (`example.com.`) *must* hold `SOA` and `NS` (and usually `MX`), you **cannot place a `CNAME` at `example.com.`**. Modern DNS hosts offer proprietary **`ALIAS` / `ANAME` / CNAME flattening**: they look up the target hostname server-side and synthesize ordinary `A`/`AAAA` answers for the apex.

### Caching, TTL and negative caching

Every RR carries a **TTL (Time to Live)** in seconds telling recursive resolvers how long they may serve that answer from memory before re-querying.

| TTL setting | Trade-off |
|---|---|
| Short (`30–60 s`) | Fast IP failover/migrations; higher query load and cache-miss latency |
| Medium (`300–3600 s`) | Balanced default for most web services |
| Long (`86400 s` = 1 day) | Minimal DNS traffic and fast hits; slow emergency cutovers |

**Negative caching (RFC 2308):** When a name does *not* exist (`NXDOMAIN`) or lacks a requested type (`NODATA`), resolvers cache that *negative* answer too — otherwise typos and bots would hammer authoritative servers constantly! The cache duration is `min(SOA record TTL, SOA MINIMUM field)` (often 300–900 s).

> [!watch] Zero-downtime IP migration recipe
> Never change an `A` record with a 24-hour TTL and immediately shut down the old server. Instead: (1) Lower TTL to `60 s` at least **24 hours ahead**. (2) After the old TTL drains everywhere, switch the `A` record. (3) Keep the old server alive during the remaining `60 s` + straggler buffer. (4) Raise the TTL back to normal.

<details class="answer">
<summary>Check: Why does `MX` record `10 mail-a.example.com` get tried before `20 mail-b.example.com`?</summary>

In `MX` records, **lower preference integer means higher priority**. Mail transfer agents attempt `10` first and fall back to `20` only if `10` is unreachable.
</details>

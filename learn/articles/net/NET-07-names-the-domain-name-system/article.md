## The 60-second version

The **Domain Name System (DNS)** is a globally distributed, hierarchical, aggressively cached key-value database translating human names (`example.com.`) into IP addresses, mail exchangers, and service metadata.

- **Hierarchy and delegation:** Read right-to-left: root (`.`), top-level domain (`com.`), delegated zone (`example.com.`). Your OS asks a **recursive resolver**, which performs **iterative queries** down from the 13 anycast root identities using **glue records** to break circular dependencies ([[NET-07.01]]).
- **Records and caching:** `A` (IPv4), `AAAA` (IPv6), `CNAME` (alias), `NS` (delegation), `MX` (mail), `TXT` (verification/SPF/DKIM), `SOA` (zone authority + negative-caching TTL). Every record expires after its **TTL**, including **`NXDOMAIN` negative answers** ([[NET-07.02]]).
- **Wire format and transports:** Classic DNS uses a 12-byte header, length-prefixed labels with compression pointers, and UDP port `53` (512-byte limit, expanded via **EDNS0**, falling back to TCP on `TC=1`). **DoT** (TCP 853), **DoH** (HTTPS 443), and **DoQ** (QUIC) encrypt queries for privacy ([[NET-07.03]]).
- **Security and failures:** Plain DNS is vulnerable to spoofing and **Kaminsky cache poisoning**. **DNSSEC** builds a cryptographic chain of trust (`DS → DNSKEY → RRSIG`) from the root zone down to every record set, proving authenticity without encrypting queries ([[NET-07.04]]).

## Use this when

**A site works for some users and fails for others right after a deploy or IP change.** Suspect DNS **TTL caching** (positive or `NXDOMAIN` negative cache) across different resolvers ([[NET-07.02]]).

**You need to migrate a domain with zero downtime.** Lower the TTL *ahead of time* (e.g., from 86400 s to 60 s), wait at least the old TTL, flip the record, then raise it back ([[NET-07.02]]).

**Email bounces or lands in spam.** Check `MX`, `TXT` (`SPF`/`DKIM`/`DMARC`), and reverse `PTR` records ([[NET-07.02]]).

**DNS suddenly returns `SERVFAIL` everywhere.** Often an expired or broken **DNSSEC signature** (`RRSIG`) or a mismatched `DS` record after a registrar change — confirm with `dig +cd` ([[NET-07.04]]).

**Not this topic:** HTTP host headers and TLS SNI/certificates live in [[NET-08]].

### Why friends see different addresses

A resolver saves an address at noon with a lifetime of 300 seconds. At 12:02 the site changes its record. You visit at 12:03. Which address might you get?

Only 180 seconds have passed, so the resolver can still use the old answer for another 120 seconds. A friend using a resolver with an empty cache may already see the new address. The two resolvers learned the answer at different times. Changing a record does not instantly empty every cache.

## When you're stuck on a problem like this

Bypass caches and walk delegation step by step using `dig`.

1. **Query authoritative servers directly.** Run `dig +trace example.com` to watch every referral from `.` down to the zone's authoritative `NS` ([[NET-07.01]]).
2. **Distinguish `NXDOMAIN` from `SERVFAIL` from `NOERROR (empty)`.**
   - `NXDOMAIN`: name genuinely does not exist.
   - `SERVFAIL`: resolver broke, timed out, or **DNSSEC validation failed**.
   - `NOERROR` with 0 answers: name exists, just no record of that *type* (e.g., asking `AAAA` when only `A` exists) ([[NET-07.02]]).
3. **Check `CNAME` chains and zone apex rules.** You cannot put a standard `CNAME` alongside `NS`/`SOA` at the zone apex (`example.com`) — use `ALIAS`/`ANAME` flattening if needed ([[NET-07.02]]).
4. **Test DNSSEC validation.** Compare `dig example.com` against `dig +cd example.com` (checking disabled). If `+cd` works while normal returns `SERVFAIL`, DNSSEC signing is broken ([[NET-07.04]]).
5. **Check truncated UDP replies (`TC` flag).** Firewalls blocking TCP port `53` break large DNSSEC or `TXT` responses ([[NET-07.03]]).

### Three small cases

**A freshly created subdomain returns "not found" even after fixing the typo.** The recursive resolver cached the initial **`NXDOMAIN`** answer using the zone's `SOA` minimum TTL. Wait out negative caching or query another resolver.

**Switching nameservers breaks the entire domain intermittently.** Missing or stale **glue records** for in-bailiwick nameservers (`ns1.example.com` inside `example.com`), or parent `DS` record still pointing to the old provider's DNSSEC key.

**Large `TXT` verification records cause lookup timeouts on corporate Wi-Fi.** DNS response exceeds 512 bytes (UDP), sets `TC=1`, and retries over TCP port `53` — which a misconfigured firewall blocked.

### DNS response codes (`RCODE`)

| Code | Name | Meaning |
|---|---|---|
| 0 | `NOERROR` | Success (check answer count!) |
| 2 | `SERVFAIL` | Upstream error or DNSSEC failure |
| 3 | `NXDOMAIN` | Domain name does not exist |
| 5 | `REFUSED` | Server policy forbids this query |

## Cheat card

- **Ports:** Plain DNS = UDP/TCP `53`; DoT = TCP `853`; DoH = TCP/UDP `443`; DoQ = UDP `853`.
- **Root servers:** 13 logical letters (`a.root-servers.net`..`m.root-servers.net`), scaled to 1,500+ physical nodes via **anycast**.
- **Core records:** `A` (IPv4), `AAAA` (IPv6), `CNAME` (alias), `NS` (authority), `MX` (mail + priority), `TXT` (arbitrary text), `PTR` (reverse IP), `SOA` (serial/timers/neg TTL), `CAA` (allowed CAs), `SRV` (service host:port).
- **DNS header:** 12 bytes (`ID`, flags, `QDCOUNT`, `ANCOUNT`, `NSCOUNT`, `ARCOUNT`).
- **DNSSEC records:** `RRSIG` (signature), `DNSKEY` (public key), `DS` (hash of child KSK placed in parent zone), `NSEC`/`NSEC3` (authenticated denial of existence).
- **Diagnostic commands:** `dig +trace example.com`, `dig @8.8.8.8 example.com A`, `dig -x 1.1.1.1`, `dig +dnssec +short example.com`.

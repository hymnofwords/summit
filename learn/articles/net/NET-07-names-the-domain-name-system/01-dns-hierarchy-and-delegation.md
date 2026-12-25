---
id: NET-07.01
title: "DNS hierarchy, delegation and resolution"
level: L1
hard: false
prereqs: ["NET-01"]
cues: ["DNS hierarchy", "FQDN", "zone vs domain", "root servers", "glue record", "recursive resolver", "iterative query", "authoritative server"]
---

DNS scales to hundreds of millions of names across the entire planet because **no single database stores all names**. Authority is delegated downward through an inverted tree, read right to left.

![DNS recursive resolution path from client through caching resolver, root server, .com TLD server, and authoritative nameserver](img/overview.svg)

### The namespace tree and zones

```text
                       .   (root zone)
            /          |          \
          com.        org.        uk.        (TLDs)
         /    \                   |
   example.  google.             ac.
      |                           |
     www.                       cam.
```

A **FQDN (Fully Qualified Domain Name)** ends with a trailing dot representing the unnamed root: `www.example.com.` (browsers normally hide the final dot). Each dot-separated segment is a **label** (max 63 bytes; total FQDN max 253 bytes).

A subtle distinction:
- A **domain** is an entire subtree of names (e.g., `example.com.` and everything underneath it).
- A **zone** is an *administrative slice* managed by one authoritative server set. If `example.com.` delegates `eng.example.com.` to a separate team's servers via `NS` records, `eng.example.com.` becomes its own zone.

### The 13 root identities and why there are really >1,500

At the top sit **13 logical root server addresses** (`a.root-servers.net` through `m.root-servers.net`). Why 13? Historically, all 13 root NS records plus their IPv4 addresses had to fit inside a single classic **512-byte UDP DNS packet**! Today, **IP anycast** ([[NET-04.05]]) replicates those 13 addresses across more than 1,500 physical servers worldwide so queries hit a nearby node in milliseconds.

### Recursive vs iterative resolution

When your browser asks for `www.example.com`:
1. Your OS checks its **stub resolver** cache and local `/etc/hosts`.
2. On a miss, it sends a **recursive query** (`RD = 1`) to a **recursive resolver** (ISP, `1.1.1.1`, or `8.8.8.8`), saying *"Please do all the chasing and return the final IP."*
3. On a cold cache, the recursive resolver fires a chain of **iterative queries** (`RD = 0`) starting from a hardcoded **root hints** file:

```text
Resolver ---> Root (.)            : "IP for www.example.com?"
Resolver <--- Root (.)            : "I don't know; ask .com NS (a.gtld-servers.net + glue IP)."
Resolver ---> .com TLD NS         : "IP for www.example.com?"
Resolver <--- .com TLD NS         : "I don't know; ask example.com NS (ns1.example.com + glue IP)."
Resolver ---> ns1.example.com     : "IP for www.example.com?"
Resolver <--- ns1.example.com     : "93.184.216.34 (TTL 3600s)."
Resolver ---> Client              : "93.184.216.34 (cached for 3600s)."
```

### Glue records: breaking the chicken-and-egg cycle

Suppose `example.com`'s authoritative nameserver is named **`ns1.example.com`** — *inside* the very zone it serves (**in-bailiwick**). When the `.com` TLD replies *"Ask `ns1.example.com`,"* the resolver would try to look up `ns1.example.com`, get referred back to `.com`, and loop forever!

To break that cycle, the parent zone (`.com`) includes the nameserver's IP address directly inside the referral's **Additional section** as a **glue record** (`ns1.example.com. IN A 192.0.2.53`).

<details class="answer">
<summary>Check: If a recursive resolver already has the `NS` record for `.com` cached, how many iterative network round trips does a cold lookup for `app.example.com` take?</summary>

**Two** round trips (skipping the root server!): one to the `.com` TLD for `example.com`'s delegation, and one to `example.com`'s authoritative server for `app.example.com`. In practice, caching hits at every level keep median DNS lookups well under 15 ms.
</details>

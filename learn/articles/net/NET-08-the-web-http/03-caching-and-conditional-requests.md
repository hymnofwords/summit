---
id: NET-08.03
title: "HTTP caching, ETags and conditional requests"
level: L2
hard: false
prereqs: ["NET-08.01"]
cues: ["HTTP caching", "Cache-Control", "ETag", "If-None-Match", "304 Not Modified", "Last-Modified", "Vary", "stale-while-revalidate", "CDN"]
---

The fastest HTTP request is the one that **never crosses the network**. HTTP defines a rich multi-tier caching contract shared by browsers, reverse proxies, and global CDNs (**RFC 9111**).

### `Cache-Control` directives

| Directive | Meaning |
|---|---|
| `max-age=N` | Response stays **fresh** for `N` seconds (no origin contact needed) |
| `s-maxage=N` | Overrides `max-age` specifically for **shared caches** (CDNs/proxies) |
| `public` / `private` | May be stored in shared caches vs **only the user's browser** |
| **`no-cache`** | *May store*, **must revalidate** with origin before every reuse |
| **`no-store`** | **Never store anywhere** (sensitive PII, tokens, banking pages) |
| `immutable` | Tells browsers not to revalidate even on manual refresh (ideal for hashed assets!) |
| `stale-while-revalidate=W` | Serve stale briefly for `W` s while refreshing asynchronously in the background |

### Conditional validation: `ETag` and `Last-Modified`

When a cached entry expires (goes **stale**), the client does not blindly re-download megabytes of unchanged bytes. It asks the origin conditionally:

```text
GET /bundle.js HTTP/1.1
If-None-Match: "v4-8f3a1c"

--- If unchanged ---
HTTP/1.1 304 Not Modified
ETag: "v4-8f3a1c"
Cache-Control: max-age=3600
(empty body!)
```

- **`ETag` / `If-None-Match`** (preferred): Opaque content validator (strong `"abc"` = byte-identical; weak `W/"abc"` = semantically equivalent, often produced when proxies gzip on the fly). Exact even for sub-second updates and safe across distributed servers when derived from a content hash rather than a local filesystem inode!
- **`Last-Modified` / `If-Modified-Since`**: 1-second HTTP-date timestamp precision; falls back gracefully when ETags aren't set, though it breaks on multiple edits within the same second or clock skew between web nodes.
- **Optimistic concurrency:** `PUT` with **`If-Match: "v4-8f3a1c"`** fails with **`412 Precondition Failed`** if someone else edited the resource in the meantime — preventing lost updates without holding long-lived database locks!

### Trace: freshness math and `stale-while-revalidate`

Suppose `/api/feed` responds at `t = 0 s` with:

```text
HTTP/1.1 200 OK
Cache-Control: public, max-age=30, s-maxage=60, stale-while-revalidate=120
Age: 0
ETag: "feed-91"
```

- **At `t = 20 s` (browser hit):** Fresh (`20 < 30`). Served locally in **0 ms** — zero packets leave the device!
- **At `t = 45 s` (new user hits CDN):** Browser cache misses; CDN checks `s-maxage=60`, sees `Age: 45 < 60`, and serves immediately with `X-Cache: HIT` without contacting origin.
- **At `t = 90 s` (CDN stale window):** `90` exceeds `s-maxage=60` yet lies inside `60 + 120 = 180 s`. The CDN serves `"feed-91"` *instantly* to the user and fires **one background revalidation** (`If-None-Match: "feed-91"`) to refresh the cache asynchronously.
- **At `t = 200 s` (past stale window):** CDN must wait synchronously for the origin before replying (receiving either `304` or a fresh `200`).

### `Vary` and cache key poisoning

A cache normally keys responses by `(method, URI)`. If `/api/news` returns compressed `br` bytes to one browser and uncompressed bytes to another, or English vs French based on `Accept-Language`, the origin **must** send:

```text
Vary: Accept-Encoding, Accept-Language
```

Missing `Vary` lets a CDN serve Brotli-compressed or wrong-language responses to the wrong users. Conversely, `Vary: User-Agent` creates thousands of cache buckets per URL and collapses your CDN hit rate! A related outage is the **thundering herd (cache stampede)**: when a popular key expires simultaneously across 5,000 requests, all 5,000 miss and hammer the origin at once. CDNs prevent this with **request coalescing** (single-flighting — only 1 request hits origin while the other 4,999 wait for its response) and `stale-if-error` to keep serving the last good copy if the origin returns `5xx`.

### Worked bandwidth example

Consider a **400 KB** dashboard JavaScript file downloaded by **50,000** returning users per day on a `100 ms` RTT link:
- **No cache (`no-store`):** `50,000 × 400 KB = 20 GB/day` of origin egress, plus hundreds of milliseconds per transfer.
- **Revalidation only (`no-cache` + `ETag`):** `50,000 × ~0.5 KB ≈ 25 MB/day` (99.8% bandwidth saved!), though every visit still stalls **1 RTT (100 ms)** waiting for `304 Not Modified`.
- **Content-hashed immutable (`max-age=31536000, immutable`):** **0 bytes and 0 ms** for returning users until a new deploy changes the filename hash!

> [!picture] The gold-standard web asset strategy
> - **Static assets (`app.8a3f1e.js`, `style.c92b04.css`):** Embed a content hash in the filename and serve `Cache-Control: public, max-age=31536000, immutable`. Instant loads, zero stale deploys!
> - **HTML entrypoints (`index.html`):** Serve `Cache-Control: no-cache` with an `ETag` so browsers always fetch updated asset hashes immediately.

<details class="answer">
<summary>Check: What is the difference between `Cache-Control: no-cache` and `Cache-Control: no-store`?</summary>

`no-cache` allows saving the response on disk/memory, **requiring revalidation** (`If-None-Match` → `304` or `200`) before each use. `no-store` forbids saving *any* copy of the response anywhere, suited for secrets and private data.
</details>

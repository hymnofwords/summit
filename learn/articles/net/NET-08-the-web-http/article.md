## The 60-second version

**HTTP** is the stateless request–response application protocol of the web. Its semantics (methods, headers, status codes, caching) stayed stable across three major wire encodings:

- **HTTP/1.1** uses human-readable text lines, persistent connections (`keep-alive`), and `chunked` transfer encoding. Methods are classified by **safety** (`GET`, `HEAD`) and **idempotency** (`GET`, `PUT`, `DELETE`, `HEAD`, `OPTIONS`) ([[NET-08.01]]).
- **State and security boundaries:** HTTP is stateless, so **cookies** carry session tokens (hardened with `HttpOnly`, `Secure`, `SameSite`). Browsers enforce the **Same-Origin Policy** and require explicit **CORS** headers (plus `OPTIONS` preflight for non-simple requests) for cross-origin reads ([[NET-08.02]]).
- **Caching:** `Cache-Control` controls freshness (`max-age`, `no-cache`, `no-store`, `immutable`), while **`ETag` / `If-None-Match`** validates stale entries cheaply with **`304 Not Modified`** ([[NET-08.03]]).
- **HTTP/2 and HTTP/3:** HTTP/2 packs concurrent **streams** into binary frames over one TCP connection with **HPACK** header compression, eliminating HTTP/1.1 pipelining limits though not TCP HoL blocking. HTTP/3 runs over **QUIC** with **QPACK**, removing cross-stream HoL blocking entirely ([[NET-08.04]]).
- **HTTPS and real-time:** **TLS 1.3** encrypts HTTP in **1 RTT** with forward secrecy, **ALPN** negotiates `h2`/`http/1.1`, and **WebSockets** or **SSE** push server events without polling ([[NET-08.05]]).

## Use this when

**Designing REST APIs or retry logic.** Only retry **idempotent** methods safely without an idempotency key ([[NET-08.01]], [[NET-09.04]]).

**Browser rejects your API call with a CORS error.** Note the server often *did* receive the request — the *browser* blocked JS from reading the reply due to missing `Access-Control-Allow-Origin` headers ([[NET-08.02]]).

**Users see stale JS/CSS after a deploy.** Add content hashes to filenames (`app.a1b2c3.js`) with `max-age=31536000, immutable`, and serve `index.html` with `no-cache` ([[NET-08.03]]).

**Choosing WebSockets vs SSE vs polling.** Pick **SSE** for server→client streams over plain HTTP; pick **WebSockets** for low-latency bidirectional messaging ([[NET-08.05]]).

**Not this topic:** TCP/QUIC packet mechanics live in [[NET-05]]; raw socket programming lives in [[NET-09]].

### A reply with no picture

Your browser has yesterday's copy of a photo and a label the server supplied for that version. Today it sends the label back with a conditional request. The server replies 304 and sends no photo. What should appear?

The browser can display its saved copy because the server confirmed that version is still valid. If the photo had changed, the server could return 200 with new bytes and a new label. A small exchange can save the cost of transferring a large file.

## When you're stuck on a problem like this

Inspect the full HTTP exchange with `curl -v` or browser DevTools Network tab.

1. **Check status code first.** `4xx` means client request problem (`401` unauthenticated vs `403` forbidden vs `404` missing vs `429` rate-limited); `5xx` means server/upstream failure (`502` bad gateway, `504` gateway timeout) ([[NET-08.01]]).
2. **Debug CORS in the `OPTIONS` preflight.** Verify `Access-Control-Allow-Origin` matches the *exact* origin (never `*` with `Allow-Credentials: true`), plus `Allow-Methods` and `Allow-Headers` ([[NET-08.02]]).
3. **Trace caching layers.** Inspect `Age`, `X-Cache`, `Vary`, and `Cache-Control` — a CDN may cache an unintended response if `Vary: Origin` or `Vary: Accept-Encoding` is missing ([[NET-08.03]]).
4. **Confirm negotiated protocol.** Look for `ALPN` (`h2` vs `http/1.1`) or `Alt-Svc: h3=":443"` in DevTools ([[NET-08.04]], [[NET-08.05]]).

### Three small cases

**`curl` succeeds on an endpoint, yet `fetch()` in Chrome fails with CORS.** `curl` does not enforce the browser Same-Origin Policy. Add the proper `Access-Control-Allow-*` response headers on the server.

**A `Cache-Control: no-cache` header still serves cached data? No — it revalidates!** `no-cache` means *"store, but revalidate with origin (`If-None-Match`) every time."* To forbid storage entirely (e.g., banking secrets), use **`no-store`**.

**A TLS handshake fails with "hostname mismatch".** The server presented a certificate whose Subject Alternative Name (SAN) did not match the requested domain — often caused by missing **SNI** on older clients or misconfigured virtual hosts.

### HTTP versions side by side

| Version | Transport | Framing | Header compression | HoL blocking |
|---|---|---|---|---|
| **HTTP/1.1** | TCP | Plain text | None | App + TCP |
| **HTTP/2** | TCP | Binary multiplexed streams | HPACK | TCP only |
| **HTTP/3** | QUIC (UDP) | Binary multiplexed streams | QPACK | Per-stream only |

## Cheat card

- **Safe + Idempotent:** `GET`, `HEAD`, `OPTIONS`.
- **Unsafe + Idempotent:** `PUT`, `DELETE`.
- **Unsafe + Non-idempotent:** `POST` (`PATCH` is normally non-idempotent).
- **Status classes:** `1xx` informational, `2xx` success (`200`, `201`, `204`), `3xx` redirect/cache (`301`, `302`, `304`, `307`, `308`), `4xx` client error (`400`, `401`, `403`, `404`, `409`, `422`, `429`), `5xx` server error (`500`, `502`, `503`, `504`).
- **Cookie hardening:** `HttpOnly; Secure; SameSite=Lax` (or `Strict`).
- **Origin definition:** `(scheme, host, port)` — all three must match exactly!
- **TLS 1.3:** 1-RTT full handshake, 0-RTT resumed, mandatory forward secrecy (ECDHE), removed RSA key transport/CBC/RC4/SHA-1.
- **Commands:** `curl -i -v example.com`, `curl --http2 -I example.com`, `openssl s_client -connect example.com:443 -servername example.com`.

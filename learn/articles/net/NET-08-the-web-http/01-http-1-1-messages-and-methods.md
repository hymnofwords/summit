---
id: NET-08.01
title: "HTTP/1.1 messages, methods and status codes"
level: L1
hard: false
prereqs: ["NET-01", "NET-05.03 (forward)"]
cues: ["HTTP/1.1", "RFC 9110", "HTTP methods", "safe", "idempotent", "status codes", "chunked encoding", "keep-alive", "pipelining"]
---

**HTTP/1.1** (semantics now unified across all versions in **RFC 9110**) transmits human-readable ASCII headers terminated by `\r\n\r\n`, followed by an optional body.

![HTTP evolution from HTTP/1.1 head-of-line blocking to HTTP/2 multiplexed streams to HTTP/3 over QUIC](img/overview.svg)

### Wire format of a request and response

```text
GET /articles/42?lang=en HTTP/1.1\r\n
Host: example.com\r\n
User-Agent: curl/8.5.0\r\n
Accept: application/json\r\n
\r\n
```

```text
HTTP/1.1 200 OK\r\n
Content-Type: application/json; charset=utf-8\r\n
Content-Length: 27\r\n
Cache-Control: max-age=60\r\n
\r\n
{"id":42,"title":"Sockets"}
```

The **`Host`** header is mandatory in HTTP/1.1: it enables **virtual hosting**, allowing thousands of distinct domains to share a single IP address and port.

### Methods: safety and idempotency

Two formal properties govern caching and safe network retries:
- **Safe:** Performing the request does not intentionally alter server state (read-only).
- **Idempotent:** Executing the exact same request $N \ge 1$ times leaves server state identical to executing it once (ignoring logging/timestamps).

| Method | Purpose | Safe? | Idempotent? |
|---|---|---|---|
| `GET` | Retrieve representation | Yes | Yes |
| `HEAD` | Retrieve headers only (no body) | Yes | Yes |
| `OPTIONS` | Inspect allowed methods / CORS preflight | Yes | Yes |
| `PUT` | Replace resource at target URI | No | Yes |
| `DELETE` | Remove resource at target URI | No | Yes |
| `POST` | Submit entity (create, action, RPC) | No | **No** |
| `PATCH` | Partially modify resource | No | Usually No |

Notice why **`307 Temporary Redirect`** and **`308 Permanent Redirect`** exist: legacy `301`/`302` let browsers silently rewrite `POST` into `GET`, whereas `307`/`308` preserve the exact original HTTP method and body.

### Message framing: `Content-Length` vs `chunked`

Because TCP is a byte stream, HTTP/1.1 must mark where one message ends so the same socket can be reused for the next (**persistent connections / `keep-alive`**, default in HTTP/1.1). Two mechanisms exist:
1. **`Content-Length: N`** — declares the exact byte count ahead of time.
2. **`Transfer-Encoding: chunked`** — used for streaming responses whose final length isn't known yet. Each chunk sends its **hex length**, `\r\n`, the bytes, and `\r\n`, ending with a zero-length chunk:

```text
5\r\n
Hello\r\n
6\r\n
 world\r\n
0\r\n
\r\n
```

> [!watch] HTTP request smuggling
> If a frontend proxy reads `Content-Length` while a backend server reads `Transfer-Encoding: chunked`, an attacker sending **both headers** tricks the two servers into disagreeing on where one request ends — smuggling a hidden second request into another user's connection! RFC 9112 strictly forbids sending both and demands rejecting ambiguous requests with `400`.

### Why HTTP/1.1 pipelining failed

HTTP/1.1 *tried* to allow sending multiple requests back-to-back without waiting for replies (**pipelining**), requiring responses to return strictly in FIFO order. One slow database query blocked every reply behind it (**application-level head-of-line blocking**), and buggy proxies corrupted responses. Browsers disabled pipelining and instead opened **6 parallel TCP connections per origin** (plus domain sharding hacks) until HTTP/2 replaced it.

### Key status codes

| Code | Meaning | Practical distinction |
|---|---|---|
| `200` / `201` / `204` | OK / Created / No Content | Standard success responses |
| `301` / `308` | Permanent redirect | Search engines & browsers cache heavily |
| `304` | Not Modified | Revalidation hit; reuse cached body |
| `400` / `422` | Bad Request / Unprocessable | Syntax error vs semantic validation failure |
| `401` / `403` | Unauthorized / Forbidden | `401` = *"who are you?"*; `403` = *"no permission"* |
| `409` / `429` | Conflict / Too Many Requests | Optimistic lock collision / rate limit (check `Retry-After`) |
| `502` / `503` / `504` | Bad Gateway / Unavailable / Timeout | Reverse proxy saw bad upstream, overload, or timeout |

<details class="answer">
<summary>Check: A client sends `POST /orders` and the TCP connection resets before receiving the response. Why is blindly retrying dangerous?</summary>

`POST` is **non-idempotent**: the server might have committed the order before the connection dropped on the reply. Safe retries require either an idempotent method or an explicit **idempotency key** header deduplicated server-side ([[NET-09.04]]).
</details>

---
id: NET-08.02
title: "Headers, cookies, Same-Origin Policy and CORS"
level: L2
hard: false
prereqs: ["NET-08.01"]
cues: ["HTTP headers", "cookies", "HttpOnly", "Secure", "SameSite", "Same-Origin Policy", "CORS", "preflight", "CSRF", "XSS"]
---

HTTP itself is **stateless** — every request stands alone. Headers supply content negotiation, authentication, browser security boundaries, and session continuity.

### Core headers and content negotiation

- **Negotiation:** Clients send `Accept: application/json`, `Accept-Encoding: br, gzip`, and `Accept-Language: en-GB`; servers reply with `Content-Type`, `Content-Encoding`, and **`Vary`** (warning caches which request headers change the response).
- **Auth:** `Authorization: Bearer <token>` carries stateless tokens (e.g., JWTs or opaque API keys).
- **Security:** `Content-Security-Policy` (mitigates XSS), `Strict-Transport-Security` (forces HTTPS), `X-Content-Type-Options: nosniff`.

### Cookies and hardening attributes

Servers attach state via `Set-Cookie`; browsers echo matching cookies automatically on future requests to that domain via `Cookie`:

```text
Set-Cookie: sid=9f8a2e...; Path=/; HttpOnly; Secure; SameSite=Lax; Max-Age=86400
```

| Attribute | Protection |
|---|---|
| **`HttpOnly`** | Hides cookie from `document.cookie` JS, limiting session theft via **XSS** |
| **`Secure`** | Transmits cookie **only over HTTPS** |
| **`SameSite=Lax`** | Blocks cookie on cross-site subrequests (`POST` forms/XHR), allowing top-level link navigations (**defends CSRF**) |
| **`SameSite=Strict`** | Blocks cookie on *all* cross-site navigations (even clicking an email link) |
| **`Domain` / `Path`** | Scopes which hosts and URL paths receive the cookie |

Note: cookies are **not** isolated by port — `host:3000` and `host:8080` share cookies over HTTP!

### The Same-Origin Policy (SOP)

Two URLs share the **same origin** if and only if all three components match exactly:
**`(scheme, host, port)`**.

| Tuple compared to `(https, app.example.com, 443)` path `/a` | Same origin? | Reason |
|---|---|---|
| `(https, app.example.com, default)` path `/b/c` | **Yes** | Default HTTPS port is `443` |
| `(http, app.example.com, default)` path `/a` | No | Scheme differs (`http` vs `https`) |
| `(https, api.example.com, default)` path `/a` | No | Host differs |
| `(https, app.example.com, 8443)` path `/a` | No | Port differs |

Under SOP, browsers allow embedding images/scripts/forms cross-origin, yet **block JavaScript** (`fetch` / `XMLHttpRequest`) from *reading* cross-origin responses unless the target server opts in via **CORS**.

### CORS and preflight requests

**CORS (Cross-Origin Resource Sharing)** lets a server explicitly authorize cross-origin JS reads:

- **Simple requests** (`GET`/`HEAD`/`POST` with safe headers and `form-data`/`text/plain`) go straight through; the browser simply checks `Access-Control-Allow-Origin` on the reply.
- **Non-simple requests** (e.g., `PUT`/`DELETE`, `Content-Type: application/json`, or custom `Authorization` header) trigger a **preflight `OPTIONS` request** *first*:

```text
OPTIONS /items HTTP/1.1
Origin: app.example.com (https)
Access-Control-Request-Method: DELETE
Access-Control-Request-Headers: Authorization

HTTP/1.1 204 No Content
Access-Control-Allow-Origin: app.example.com (https)
Access-Control-Allow-Methods: GET, POST, DELETE
Access-Control-Allow-Headers: Authorization
Access-Control-Max-Age: 600
```

> [!watch] Two classic CORS traps
> 1. **`Access-Control-Allow-Origin: *` cannot be combined with `Access-Control-Allow-Credentials: true`** (browsers reject it outright). Echo the exact allowlisted origin and add `Vary: Origin`!
> 2. **CORS is a *browser* defense, not a server firewall.** Attackers using `curl` or Python ignore CORS completely — always enforce authentication and authorization on the server.

<details class="answer">
<summary>Check: Does `fetch` to `api.example.com/data` (method `POST`, header `Content-Type: application/json`) from origin `app.example.com` trigger a preflight `OPTIONS`?</summary>

**Yes.** `application/json` is not one of the three legacy simple content types (`application/x-www-form-urlencoded`, `multipart/form-data`, `text/plain`), so the browser sends an `OPTIONS` preflight before issuing the `POST`.
</details>

---
id: NET-08.05
title: "HTTPS, TLS 1.3, WebSockets and SSE"
level: L2
hard: false
prereqs: ["NET-08.01", "NET-07.01"]
cues: ["HTTPS", "TLS 1.3", "RFC 8446", "forward secrecy", "SNI", "ALPN", "HSTS", "WebSockets", "SSE", "long polling"]
---

Plain HTTP travels in cleartext across Wi-Fi, ISPs, and routers. **HTTPS** wraps HTTP inside **TLS (Transport Layer Security)**, providing **confidentiality**, **integrity**, and **server authentication**.

### The TLS 1.3 handshake (RFC 8446)

TLS 1.2 required **2 RTT** after TCP's handshake; **TLS 1.3** cuts it to **1 RTT** (by sending ephemeral ECDHE key shares optimistically in the very first `ClientHello`!) and deletes obsolete, weak ciphers (RSA key transport, CBC, RC4, SHA-1, static DH).

```text
Client                                          Server
  |--- 1. ClientHello (SNI, ALPN, key_share) ---->|
  |<-- 2. ServerHello (chosen cipher, key_share) -|   (keys derived now!)
  |       {EncryptedExtensions, Certificate,      |
  |        CertificateVerify, Finished}           |
  |       (server can already send encrypted app) |
  |--- 3. {Finished} + HTTP GET ----------------->|   <-- 1 RTT total!
```

Three core mechanics make modern multi-tenant HTTPS possible:
- **Forward secrecy:** Every session negotiates fresh ephemeral **ECDHE** (e.g., `X25519`) keys. Even if an attacker steals the server's private TLS certificate years later, past recorded traffic **cannot be decrypted**.
- **SNI (Server Name Indication):** Sent in `ClientHello` so a shared load balancer picks the right certificate *before* decrypting the HTTP `Host` header. (Encrypting SNI via **ECH** is rolling out.)
- **ALPN (Application-Layer Protocol Negotiation):** Negotiates `h2` vs `http/1.1` right inside the TLS handshake, saving an extra round trip.
- **Certificate chain & HSTS:** Browsers verify the leaf cert → intermediate CA → trusted root CA store, checking expiration and SAN hostname. **`Strict-Transport-Security`** (HSTS) pins HTTPS so attackers cannot downgrade future visits to plaintext HTTP.

### Pushing data from server to browser

HTTP is strictly client-initiated. Three patterns support real-time updates:

| Technique | Direction | Transport | Best use case |
|---|---|---|---|
| **Long polling** | Simulated push | Standard HTTP | Legacy fallback; holds request open until data arrives |
| **SSE** (Server-Sent Events) | **Server → Client** | Standard HTTP (`text/event-stream`) | LLM token streaming, live dashboards, notifications (built-in auto-reconnect!) |
| **WebSockets** (RFC 6455) | **Full-duplex** | Upgraded TCP (`ws://`/`wss://`) | Chat, collaborative editors, multiplayer web games |

**WebSockets** begin as an ordinary HTTP/1.1 request carrying `Upgrade: websocket` and `Sec-WebSocket-Key`; the server responds **`101 Switching Protocols`**, and the socket switches permanently to lightweight binary/text message frames (2–14 byte header, preserving message boundaries!).

> [!why] When SSE beats WebSockets
> If data flows primarily **server → client** (e.g., streaming AI responses or ticker updates), **SSE** is simpler, works seamlessly through HTTP/2 multiplexing (sharing one connection!), passes strict proxies, and gives automatic browser reconnection with `Last-Event-ID`. Reach for WebSockets only when clients also send frequent low-latency frames.

<details class="answer">
<summary>Check: Why does TLS 1.3 mandate ephemeral Diffie-Hellman (ECDHE) rather than encrypting the session key directly with the server's RSA public key?</summary>

Direct RSA key transport lacks **forward secrecy**: compromising the server's long-term private key lets an eavesdropper decrypt every historical capture retroactively. Ephemeral ECDHE keys exist only in RAM for one connection and are discarded immediately afterward.
</details>

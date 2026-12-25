---
id: NET-08.04
title: "HTTP/2 and HTTP/3: binary framing and multiplexing"
level: L2
hard: false
prereqs: ["NET-08.01", "NET-05.05 (forward)"]
cues: ["HTTP/2", "HTTP/3", "RFC 9113", "RFC 9114", "binary framing", "multiplexing", "HPACK", "QPACK", "server push", "flow control"]
---

Modern web pages fetch 50–150 resources from multiple APIs and CDNs. HTTP/1.1's text format and one-request-per-connection constraint forced clunky workarounds (CSS sprites, JS bundling, domain sharding, 6 parallel TCP sockets). **HTTP/2 (RFC 9113)** and **HTTP/3 (RFC 9114)** redesign the wire encoding while keeping HTTP semantics unchanged.

### HTTP/2: binary framing layer and streams

HTTP/2 replaces newline-delimited ASCII with **binary frames** carrying a 9-byte header (`length`, `type`, `flags`, **`stream_id`**):
- **Frames:** `HEADERS`, `DATA`, `SETTINGS`, `WINDOW_UPDATE`, `PING`, `RST_STREAM`, `GOAWAY`.
- **Streams:** Lightweight virtual channels inside **one single TCP connection** (client opens odd IDs `1, 3, 5…`; server uses even IDs). Frames from dozens of concurrent requests and responses **interleave freely** — completely eliminating HTTP/1.1 application-level HoL blocking!
- **Per-stream flow control:** `WINDOW_UPDATE` frames prevent one huge video stream from starving tiny JSON API calls inside the same connection.
- **Server Push (deprecated):** Originally allowed servers to proactively push CSS/JS before requested; proved hard to coordinate with browser caches and was removed from major browsers in favor of **`103 Early Hints`**.

### Header compression: HPACK vs QPACK

HTTP headers repeat on nearly every request (`Cookie`, `User-Agent`, `Accept-Encoding`). HTTP/2 compresses them with **HPACK (RFC 7541)** using:
1. A static table of 61 common headers (e.g., `:method: GET` = 1 byte!).
2. A **dynamic table** storing headers seen earlier on the same connection.
3. Static Huffman encoding.

Because HTTP/2 runs over ordered TCP, both ends update the dynamic table in exact lockstep. Earlier **CRIME/BREACH** attacks proved naive zlib/DEFLATE leaked secrets via compressed length; HPACK resists them by marking sensitive headers "never indexed" and avoiding arbitrary sliding-window compression.

In **HTTP/3** (over **QUIC**), frames from different streams can arrive **out of order**, so HTTP/2's lockstep HPACK dynamic table would deadlock! HTTP/3 replaces it with **QPACK (RFC 9204)**, using dedicated unidirectional encoder/decoder streams and explicit table insertion tracking so out-of-order streams decode immediately without stalling.

### Why HTTP/3 wins on lossy networks

| Bottleneck | HTTP/1.1 | HTTP/2 (over TCP) | HTTP/3 (over QUIC) |
|---|---|---|---|
| Connections per origin | ~6 | 1 | 1 |
| App-level HoL blocking | Yes | No | No |
| **TCP-level HoL blocking** | Per socket | **Yes (1 drop stalls ALL streams!)** | **No (per-stream!)** |
| Cold handshake (with TLS 1.3) | 2 RTT | 2 RTT | **1 RTT** (0-RTT resumed) |
| IP/network change (Wi-Fi→5G) | Drops | Drops | Seamless (Connection ID) |

Discovery works smoothly: a server running HTTP/2 replies with **`Alt-Svc: h3=":443"; ma=86400`**, inviting the browser to race or upgrade subsequent visits to HTTP/3 over UDP port `443`.

<details class="answer">
<summary>Check: Why couldn't HTTP/3 reuse HPACK unchanged from HTTP/2?</summary>

HPACK requires frames to modify its dynamic header table in exact global order across the connection. Over QUIC, independent streams can arrive out of order after packet loss; QPACK decouples table updates so losing one stream's packet does not stall header decoding on unrelated streams.
</details>

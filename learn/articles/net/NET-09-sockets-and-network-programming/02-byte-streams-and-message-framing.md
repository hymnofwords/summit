---
id: NET-09.02
title: "Byte streams, message framing and endianness"
level: L2
hard: false
prereqs: ["NET-09.01"]
cues: ["message framing", "short read", "partial send", "length prefix", "delimiter framing", "endianness", "network byte order", "htons", "ntohl", "half-close"]
---

The #1 bug in beginner TCP code is assuming **one `send()` arrives as one `recv()`**. It does not! TCP is an unstructured **byte stream**: the kernel may coalesce two 50-byte sends into one 100-byte read, or split one 500-byte send into `137`, `200`, and `163`-byte reads depending on MSS, Nagle, and socket buffers.

### Two standard framing protocols

Every application running atop TCP must explicitly define **message boundaries**:

| Strategy | Format | Pros & cons |
|---|---|---|
| **Delimiter-based** | Terminate each message with `\n` or `\r\n\r\n` | Human-readable (HTTP/1.1, Redis RESP, SMTP); must escape delimiter or restrict alphabet |
| **Length-prefixed** | Send fixed-size byte count `L` (e.g., 4-byte uint32) followed by `L` raw bytes | Binary-safe, zero escaping, fast exact allocation (Kafka, PostgreSQL, gRPC, TLS) |

### Endianness: network byte order is big-endian

x86/ARM CPUs store integers in **little-endian** (least-significant byte first), whereas RFC protocols standardize **network byte order** as **big-endian** (most-significant byte first). Passing raw integers without converting (`htons`/`ntohs` for 16-bit, `htonl`/`ntohl` for 32-bit, or `!I` in Python `struct`) silently scrambles numbers across architectures!

For example, the 32-bit length `0x00000102` (258) travels on the wire as `00 00 01 02`.

### Correct length-prefixed framing in Python

Always enforce a **maximum frame size** so a buggy or malicious peer sending `0xFFFFFFFF` (4 GiB) cannot trigger an instant out-of-memory crash!

```python
import struct

MAX_FRAME = 16 * 1024 * 1024  # 16 MiB safety cap

def recv_exact(sock, n: int) -> bytes:
    buf = bytearray()
    while len(buf) < n:
        chunk = sock.recv(n - len(buf))
        if not chunk:
            raise ConnectionError("Unexpected EOF while reading frame")
        buf.extend(chunk)
    return bytes(buf)

def send_frame(sock, payload: bytes) -> None:
    if len(payload) > MAX_FRAME:
        raise ValueError("Frame exceeds maximum allowed size")
    header = struct.pack("!I", len(payload))  # '!' = big-endian (network order) uint32
    sock.sendall(header + payload)

def recv_frame(sock) -> bytes:
    (length,) = struct.unpack("!I", recv_exact(sock, 4))
    if length > MAX_FRAME:
        raise ValueError(f"Frame too large: {length}")
    return recv_exact(sock, length)
```

### Clean shutdown vs half-close

Calling **`shutdown(SHUT_WR)`** sends a TCP `FIN` while keeping your receive direction open — letting a client signal *"end of request"* while still reading the server's reply. Calling **`close()`** decrements the socket fd's reference count and tears down both directions once it hits zero (or sends `RST` if unread data remains in the receive queue!).

<details class="answer">
<summary>Check: A client writes two consecutive 10-byte frames with `send_frame()`. Why must the server call `recv_exact(sock, 4)` rather than trusting a single `sock.recv(4)`?</summary>

Even for a 4-byte header, a single `sock.recv(4)` is legally allowed to return 1, 2, or 3 bytes under heavy fragmentation or kernel buffering. Looping until `len(buf) == n` guarantees complete headers and payloads every time.
</details>

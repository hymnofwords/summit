## The 60-second version

IP delivers packets between *hosts*; the **transport layer** delivers messages between *processes* on those hosts using 16-bit **port numbers**.

- **UDP** adds an 8-byte header (ports, length, checksum) on top of IP: message-preserving, connectionless, zero handshake latency, no delivery or ordering guarantees ([[NET-05.01]]).
- **Reliable delivery** over an unreliable channel builds from **stop-and-wait** to pipelined sliding windows (**Go-Back-N** and **Selective Repeat**), trading receiver buffering against duplicate retransmissions ([[NET-05.02]]).
- **TCP** implements a reliable, full-duplex, **ordered byte stream**. It opens with a **3-way handshake** (`SYN`, `SYN-ACK`, `ACK`), tracks an 11-state connection machine, and finishes with a 4-way teardown holding `TIME_WAIT` for `2 × MSL` ([[NET-05.03]]).
- **Flow control and RTT:** TCP prevents overflowing the receiver via the advertised **receive window (`rwnd`)**, handles selective loss recovery with **SACK**, and sets its retransmission timeout (**RTO**) using **Jacobson/Karels** EWMA smoothing plus **Karn's algorithm** ([[NET-05.04]]).
- **Modern transport (QUIC):** TCP's strict byte-order guarantee causes **head-of-line blocking** when multiplexing multiple independent streams. **QUIC** runs over UDP with built-in TLS 1.3 and independent streams, eliminating transport HoL blocking and supporting seamless Wi-Fi-to-cellular migration ([[NET-05.05]]).

## Use this when

**Choosing TCP vs UDP vs QUIC for a new protocol.** Decide whether you need strict reliability, low latency without HoL blocking, or multicast/broadcast simplicity ([[NET-05.01]], [[NET-05.05]]).

**A server refuses to restart with `Address already in use`.** Old sockets remain in `TIME_WAIT` (normal after active close); configure `SO_REUSEADDR` ([[NET-05.03]], [[NET-09.01]]).

**Throughput flatlines even with low packet loss.** Check whether the receiver's `rwnd` is hitting zero (slow consumer) or whether `BDP > rwnd` without TCP window scaling ([[NET-05.04]]).

**A single dropped packet pauses unrelated downloads inside HTTP/2.** You are seeing TCP head-of-line blocking — upgrade to HTTP/3 over QUIC ([[NET-05.05]]).

**Not this topic:** how TCP throttles its sending rate for *network* congestion (`cwnd`, slow start, CUBIC, BBR) is in [[NET-06]]; socket syscalls and framing patterns are in [[NET-09]].

### Where did the message boundary go?

A sender writes the words red and blue in two calls to a TCP socket. The receiver reads seven bytes and sees redblue. Has anything gone wrong?

TCP delivered the bytes in order. It gives the receiver a stream, so a read can end anywhere, even halfway through red. If the words are separate messages, the application needs a rule such as a length before each word. UDP preserves datagram boundaries, though a datagram may never arrive.

## When you're stuck on a problem like this

Match the observable symptom to the transport mechanism.

1. **Connection refused vs timed out:** `RST` returned immediately means nothing is listening on that port (or firewall actively rejects). Timeout means `SYN` packets are dropped silently ([[NET-05.03]]).
2. **Half-message or glued-message bugs:** TCP has **no message boundaries** — add length-prefix or delimiter framing ([[NET-05.03]], [[NET-09.02]]).
3. **Many sockets stuck in `CLOSE_WAIT`:** Your *application* forgot to call `close()` after the peer sent `FIN`. `TIME_WAIT` is normal; accumulating `CLOSE_WAIT` is a resource leak ([[NET-05.03]]).
4. **Slow throughput on long-haul links:** Compare `max_window / RTT` against link bandwidth. Without Window Scaling (RFC 7323), 65,535 bytes over a 100 ms RTT caps throughput at just **5.2 Mbps**! ([[NET-05.04]]).
5. **UDP drops silently under load:** Check OS receive socket buffers (`SO_RCVBUF` / `netstat -su`), as UDP offers no flow control ([[NET-05.01]]).

### Three small cases

**A server accumulates 40,000 `TIME_WAIT` sockets while acting as a reverse proxy.** It opens and immediately closes short-lived backend connections. Enable HTTP keep-alive connection pooling instead of disabling `TIME_WAIT` dangerously.

**A client receives zero bytes (`recv() == 0`) followed by broken pipe on write.** The peer cleanly sent `FIN` (EOF on its send side) and possibly closed completely. Handle EOF cleanly and drain/close your socket.

**A video chat app freezes for 2 seconds whenever 1% of packets drop.** It ran over TCP, waiting for retransmitted frames before delivering fresh ones. Use UDP (WebRTC/RTP) or QUIC datagrams so stale frames are skipped.

### TCP vs UDP vs QUIC

| Property | UDP | TCP | QUIC (RFC 9000) |
|---|---|---|---|
| Unit of data | Datagram (message) | Byte stream | Multiplexed streams + datagrams |
| Connection setup | 0 RTT | 1 RTT (+ 1–2 RTT TLS) | 1 RTT (0-RTT resumed) |
| Reliability & order | None | Per-connection | Per-stream |
| Transport HoL blocking | None | Yes | No |
| Encryption | External (DTLS) | External (TLS) | Built-in TLS 1.3 |
| Connection migration | App-managed | No (tied to 4-tuple) | Yes (Connection ID) |

## Cheat card

- **Socket demux:** UDP uses `(dst IP, dst port)` (2-tuple); TCP uses `(src IP, src port, dst IP, dst port)` (4-tuple).
- **Port ranges:** `0–1023` well-known, `1024–49151` registered, `49152–65535` ephemeral.
- **Headers:** UDP = **8 bytes**; TCP = **20 bytes** (up to 60 with options).
- **TCP flags:** `SYN`, `ACK`, `FIN`, `RST`, `PSH`, `URG`, `ECE`, `CWR`.
- **Sequence accounting:** `SYN` and `FIN` each consume **1 sequence number**; pure `ACK` consumes **0**.
- **TIME_WAIT:** `2 × MSL` (often 60 s on Linux) on the side that initiates active close.
- **Sliding window max sequence reuse:**
  - Go-Back-N: $W_s \le 2^k - 1$
  - Selective Repeat: $W_s = W_r \le 2^{k-1}$
- **Jacobson/Karels RTO:**
  - `SRTT = (1 - α)·SRTT + α·R` (`α = 1/8`)
  - `RTTVAR = (1 - β)·RTTVAR + β·|SRTT - R|` (`β = 1/4`)
  - `RTO = SRTT + max(G, 4·RTTVAR)`

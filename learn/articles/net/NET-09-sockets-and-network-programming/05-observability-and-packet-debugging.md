---
id: NET-09.05
title: "Network observability and packet debugging"
level: L2
hard: false
prereqs: ["NET-09.01", "NET-03.01", "NET-05.03"]
cues: ["tcpdump", "Wireshark", "BPF filter", "ss", "curl timing", "strace", "PMTU black hole", "TTFB"]
---

When logs say *"connection reset"* or *"timed out"*, guessing wastes hours. Three command-line tools expose the exact truth from application syscalls down to raw wire frames.

### 1. Inspect socket states with `ss`

On Linux, **`ss`** replaces legacy `netstat` using fast netlink sockets:

```bash
ss -tulnp                    # Listening TCP/UDP ports + owning PIDs
ss -s                        # Summary of ESTABLISHED, TIME_WAIT, CLOSE_WAIT
ss -ti dst 93.184.216.34     # Internal TCP state: cubic/bbr, cwnd, rtt, retrans, rwnd
```

Look immediately for two smoking guns:
- Rising **`CLOSE_WAIT`** count → local process leaked sockets by skipping `close()`.
- `Recv-Q` matching `Send-Q` on a `LISTEN` socket → server cannot keep up with `accept()`.

### 2. Isolate latency stages with `curl`

Time each phase separately instead of blaming "the network":

```bash
curl -sS -o /dev/null -w \
  "dns=%{time_namelookup}s tcp=%{time_connect}s tls=%{time_appconnect}s ttfb=%{time_starttransfer}s total=%{time_total}s\n" \
  "example.com:443"
```

Subtract adjacent timestamps to pinpoint the culprit:
- `dns` high → resolver/DNSSEC delay.
- `tcp - dns` high → network RTT or packet loss on `SYN`.
- `tls - tcp` high → extra handshake RTTs or slow OCSP/CPU.
- `ttfb - tls` high → **backend server processing**, not the network!

### 3. Capture packets with `tcpdump` and BPF filters

`tcpdump` reads packets directly from the NIC (via kernel **BPF** filters compiled to bytecode so irrelevant traffic is dropped fast):

```bash
tcpdump -nn -i any 'tcp port 443 and host 93.184.216.34'   # Live readable view
tcpdump -nn -s 0 -w trace.pcap 'port 8080'                # Full capture for Wireshark
tcpdump -nn 'tcp[tcpflags] & (tcp-syn|tcp-rst) != 0'      # Only handshakes & resets
```

Key flags: `-nn` skips slow DNS/port name lookups (never omit `-nn` when debugging DNS!). Save `.pcap` files for **Wireshark** when analyzing TLS alerts, retransmissions, SACK holes, or `ZeroWindow` stalls visually.

> [!picture] Classic Wireshark patterns at a glance
> - **`TCP RST` right after `SYN`:** Nothing listening on port, or firewall actively rejecting.
> - **Repeated `SYN` with no reply:** Silently dropped by firewall, bad route, or host down.
> - **`TCP Dup ACK` × 3 + `Fast Retransmission`:** Isolated packet drop; recovery healthy.
> - **Handshake works, then big packet stalls forever:** **PMTU black hole** (check ICMP Type 3 Code 4 filtering!).
> - **`TCP ZeroWindow`:** Receiving app stopped calling `recv()`.

<details class="answer">
<summary>Check: `curl -w` reports `dns=0.004s tcp=0.024s tls=0.068s ttfb=2.450s total=2.460s`. Where is almost all of the delay?</summary>

The network handshake (`tcp=24 ms`) and TLS (`44 ms` delta) were fast; **`ttfb - tls = 2.382 seconds`** was spent waiting for the server to compute and start sending the response! Profile the backend/database, not the network.
</details>

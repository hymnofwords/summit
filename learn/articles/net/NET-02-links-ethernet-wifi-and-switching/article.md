## The 60-second version

The **link layer** moves a **frame** across one hop: from a laptop to a Wi-Fi access point, or from a server NIC to a switch port. Every hop strips the previous link header and writes a new one, while the IP packet inside remains unchanged.

- **Ethernet (IEEE 802.3)** wraps an IP packet in a 14-byte header (6-byte destination MAC, 6-byte source MAC, 2-byte EtherType) plus a 4-byte CRC-32 trailer ([[NET-02.01]]).
- **Switches** learn which MAC address lives on which port by reading source addresses on incoming frames, flooding only unknowns and broadcasts, and using **Spanning Tree Protocol (STP)** to block redundant loops ([[NET-02.02]]).
- **Error detection** uses framing boundaries plus checksums; **CRC-32** catches every single-bit error, every two-bit error, every odd number of bit errors, and every burst up to 32 bits ([[NET-02.03]]).
- **Shared wired media** used **CSMA/CD** (listen, transmit, detect collisions, back off exponentially), which disappeared once switched full-duplex Ethernet gave every host its own wires ([[NET-02.04]]).
- **Wi-Fi (IEEE 802.11)** cannot detect collisions while transmitting over radio, so it uses **CSMA/CA** with acknowledgements, random back-off, and optional RTS/CTS reservations to handle hidden terminals ([[NET-02.05]]).

## Use this when

**A host has an IP address and link light, yet cannot reach its gateway.** Check ARP resolution, VLAN tags, duplex mismatch, and switch port state ([[NET-02.01]], [[NET-02.02]]).

**Broadcast traffic suddenly saturates a LAN.** Suspect a switching loop caused by disabled or misconfigured STP, or an oversized flat broadcast domain without VLANs ([[NET-02.02]]).

**A wired link drops packets or reports CRC errors.** Inspect physical cabling, SFP optics, autonegotiation/duplex mismatches, and NIC error counters ([[NET-02.03]], [[NET-02.04]]).

**Wi-Fi feels slow or erratic despite high signal bars.** Look for co-channel interference, hidden terminals, high retry rates, and legacy clients forcing low airtime efficiency ([[NET-02.05]]).

**You are tuning jumbo frames or MTU.** Remember that Ethernet's default 1500-byte payload excludes the 14-byte header, optional 4-byte 802.1Q tag, and 4-byte FCS ([[NET-02.01]]).

**Not this topic:** IP addressing, subnet masks, and DHCP live in [[NET-03]]; multi-hop routing tables live in [[NET-04]].

### How a switch learns

A new switch sees a frame from A on port one addressed to B. It has never heard from B. What can it write down with confidence?

It can record that A is reachable through port one. It sends the unknown destination frame out the other eligible ports in that network. When B replies through port three, the switch learns B's location too. The next frame from A to B can go straight to port three. Learning comes from watching who spoke.

## When you're stuck on a problem like this

Diagnose link-layer faults from the cable or radio upward.

1. **Check physical carrier and rate.** Is the link up? What speed and duplex were negotiated? Half-duplex on one end and full-duplex on the other produces late collisions and terrible throughput ([[NET-02.04]]).
2. **Inspect NIC error counters.** Rising `RX errors`, `CRC`, or `frame` counters point to bad cabling, interference, or a faulty transceiver ([[NET-02.03]]).
3. **Check VLAN membership.** An untagged frame arriving on a tagged trunk port (or on the wrong VLAN ID) is silently dropped by the switch ([[NET-02.01]]).
4. **Verify MAC learning and STP.** On managed switches, inspect the CAM table and check whether a port is stuck in `BLOCKING` or `LISTENING`, or rapidly changing topology ([[NET-02.02]]).
5. **Check ARP.** If the switch forwards fine yet ping fails, see whether the destination IP resolves to a MAC address ([[NET-02.01]], [[NET-03]]).
6. **On Wi-Fi, measure retries and channel utilization.** High signal strength (RSSI) means little if ten neighboring networks share the same 20 MHz channel ([[NET-02.05]]).

### Three small cases

**A newly plugged switch takes down the entire office LAN.** Two cables create a loop between unmanaged switches. Broadcast frames multiply exponentially (a broadcast storm). Enabling STP/RSTP and storm control on access switches isolates loops.

**A server negotiates 1000BASE-T but gets 15 Mbps upload with late collisions.** One side was forced to full-duplex while the other fell back to half-duplex under autonegotiation failure. Reset both sides to autonegotiate.

**Packets larger than 1496 bytes vanish on a VLAN trunk.** An older switch port lacked 4-byte headroom for the 802.1Q tag (1522-byte total frame vs 1518-byte limit). Enable baby-giant/VLAN MTU support.

### Wired vs wireless link trade-offs

| Property | Switched Ethernet (802.3) | Wi-Fi (802.11) |
|---|---|---|
| Duplex | Full-duplex point-to-point | Half-duplex shared medium |
| Collision handling | None needed in full-duplex | CSMA/CA + ACK + RTS/CTS |
| Header overhead | 18 bytes (+4 VLAN) | 24–36 bytes (+ PHY preamble) |
| Frame delivery | Unreliable (no L2 ACK) | Positive L2 ACK + retries |
| Security boundary | Physical port / 802.1X | WPA2/WPA3 encryption |

## Cheat card

| Concept | Key fact |
|---|---|
| MAC address | 48 bits (OUI 24 + NIC 24); `ff:ff:ff:ff:ff:ff` is broadcast |
| Ethernet II header | 6 dst + 6 src + 2 EtherType = 14 bytes |
| EtherType values | `0x0800` IPv4, `0x0806` ARP, `0x8100` 802.1Q VLAN, `0x86DD` IPv6 |
| Frame sizes | Min 64 bytes (46 B payload); standard max 1518 B (1522 B VLAN); jumbo 9000 B payload |
| CRC-32 | 4-byte FCS; catches all 1-bit, 2-bit, odd, and ≤ 32-bit burst errors |
| Switch operations | Learn source MAC, forward known unicast, flood unknown/broadcast/multicast |
| Collision vs broadcast domain | Switches split collision domains per port; routers/VLANs split broadcast domains |
| STP (802.1D / RSTP 802.1w) | Elects root bridge (lowest Bridge ID), blocks redundant links into a loop-free tree |
| CSMA/CD slot time | 512 bit-times (64 bytes) at 10/100 Mbps; backoff in `[0, 2^k - 1]` slots |
| Wi-Fi IFS order | SIFS < PIFS < DIFS (ACK/CTS win channel access immediately) |
| Hidden terminal | Solved by RTS/CTS setting the NAV timer on overhearing stations |

**Quick rules of thumb.**

- Check `ip link` and `ethtool eth0` (Linux) for link speed, duplex, MTU, and CRC counters.
- Check `bridge fdb show` or switch `show mac address-table` to trace where a MAC lives.
- Ethernet's payload CRC is *checked* on every switch hop; a corrupted frame is discarded silently.
- Remember: **MAC addresses are local to one hop; IP addresses persist end-to-end** (barring NAT).

---
id: NET-02.04
title: "Shared media and CSMA/CD"
level: L2
hard: false
prereqs: ["NET-02.01"]
cues: ["ALOHA", "slotted ALOHA", "CSMA", "CSMA/CD", "binary exponential backoff", "collision", "minimum frame size", "duplex mismatch", "late collision"]
---

Whenever multiple stations share one physical channel (a classic coaxial cable, a hub, or a radio frequency), two stations transmitting simultaneously cause their signals to interfere and corrupt both frames — a **collision**. Medium Access Control (MAC) protocols coordinate who speaks and when.

### From ALOHA to Carrier Sense

**Pure ALOHA** (1970, University of Hawaii radio network) used the simplest possible rule: transmit immediately whenever a frame is ready; if no ACK arrives, wait a random interval and retry. A frame of duration $T$ is vulnerable to any other frame starting during an interval of width **$2T$** (either just before it starts or while it is transmitting). Assuming Poisson arrivals at total offered load $G$ frames per frame time, throughput is:

$$S_{\text{pure}} = G e^{-2G} \implies S_{\max} = \frac{1}{2e} \approx 18.4\% \quad (\text{at } G = 0.5)$$

**Slotted ALOHA** synchronized transmissions into fixed time slots of length $T$, halving the vulnerable period to $T$:

$$S_{\text{slotted}} = G e^{-G} \implies S_{\max} = \frac{1}{e} \approx 36.8\% \quad (\text{at } G = 1)$$

**CSMA (Carrier Sense Multiple Access)** adds common courtesy: *listen before talking*. If the channel is busy, defer transmission until it becomes idle. Yet collisions still occur because signals travel at finite speed — station `B` may begin sending before the first bit from station `A` finishes propagating across the cable.

### CSMA/CD: listen while talking

Original shared Ethernet (IEEE 802.3) ran on half-duplex copper, where a transceiver can detect abnormal voltage spikes caused by two simultaneous senders. **CSMA/CD (Collision Detection)** combines carrier sense with immediate abort:

1. **Carrier sense:** Wait until the wire is idle for one Interframe Gap (96 bit-times).
2. **Transmit & monitor:** Send the frame while reading back the wire voltage.
3. **Collision detected:** Stop transmitting the payload immediately, send a **48-bit jam signal** so every station notices the collision, and increment the attempt counter $k$.
4. **Binary exponential backoff:** If $k = 16$, abort and report an error. Otherwise choose an integer $r$ uniformly from:
   $$r \in \{0, 1, 2, \dots, 2^{\min(k, 10)} - 1\}$$
   Wait $r \times \text{slot\_time}$ (where 1 slot time = **512 bit-times**) and go back to step 1.

Capping the exponent at 10 bounds the maximum random delay to $1023$ slot times, preventing absurdly long pauses during transient congestion while still spreading up to 1024 contending stations.

### Why Ethernet's minimum frame is 64 bytes

Suppose station `A` at one end of a cable of one-way propagation delay $\tau$ starts sending a frame. Just before its first bit arrives at `B` (at time $\tau - \epsilon$), `B` senses an idle cable and starts transmitting. The collision signal takes another $\tau$ to travel back to `A`.

So `A` only learns of the collision up to time **$2\tau$** after starting! If `A` finishes transmitting a tiny frame *before* $2\tau$, `A` assumes delivery succeeded and moves on. Therefore, every valid frame must last at least one round-trip propagation time:

$$T_{\text{frame}} = \frac{L_{\min}}{R} \ge 2\tau \implies L_{\min} \ge 2\tau \cdot R$$

#### Worked example: 10 Mbps and 100 Mbps cable limits

At 10 Mbps (`R = 10^7` bit/s), IEEE 802.3 fixed the slot time at $L_{\min} = 512\text{ bits} = 64\text{ bytes}$ ($51.2\text{ }\mu\text{s}$). Assuming signal speed $v \approx 2 \times 10^8\text{ m/s}$:

$$d_{\max} = \frac{v \cdot T_{\text{slot}}}{2} = \frac{2 \times 10^8 \times 51.2 \times 10^{-6}}{2} = 5120\text{ m}$$

In practice, repeater delays capped the maximum Ethernet collision diameter at **2500 m** (10BASE5). When bandwidth jumped $10\times$ to 100 Mbps (`Fast Ethernet`), keeping the 64-byte minimum frame meant shrinking the maximum collision diameter by $10\times$ to **~200 m**! At 1 Gbps (`1000BASE-T`), a 64-byte half-duplex frame would allow only ~20 m, which forced standards to introduce carrier extension — and quickly rendered half-duplex obsolete.

### Efficiency of CSMA/CD and modern full-duplex

If $a = \tau / T_{\text{frame}}$ denotes the ratio of propagation delay to frame time, CSMA/CD's maximum channel efficiency approaches:

$$\eta \approx \frac{1}{1 + 5a}$$

When frames are long relative to the cable ($a \ll 1$), efficiency exceeds 90%. When links become very fast or very long ($a \gg 1$), efficiency collapses.

Modern Ethernet eliminates shared media altogether: **switched full-duplex Ethernet** uses dedicated transmit and receive lanes between each host NIC and its switch port. With only one sender per wire direction, collisions are physically impossible, CSMA/CD is turned off, and 10G/100G/400G Ethernet achieves 100% directional link utilization with no cable-length bound tied to 64 bytes.

> [!watch] What causes "late collisions" today?
> A collision detected *after* the first 64 bytes (512 bit-times) is a **late collision**. On modern hardware, it almost always indicates a **duplex mismatch**: one end is forced to full-duplex (transmitting whenever it wants, disabling CSMA/CD) while the other autonegotiated half-duplex (detecting collisions when both talk at once). Throughput collapses under TCP retransmissions. Fix it by setting both sides to autonegotiate.

<details class="answer">
<summary>Check: After 3 consecutive collisions in CSMA/CD, what is the expected backoff delay in bit-times?</summary>

With $k = 3$, $r$ is drawn uniformly from $\{0, 1, \dots, 2^3 - 1\} = \{0, \dots, 7\}$. The mean value of $r$ is $3.5$ slot times. Since 1 slot time = 512 bit-times, the expected wait is $3.5 \times 512 = 1792$ bit-times (about $179.2\text{ }\mu\text{s}$ at 10 Mbps).
</details>

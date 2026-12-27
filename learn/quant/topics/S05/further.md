# Going further · From the wire to your code

*Optional. This sheet goes deeper than the five lessons and does not count towards completing the topic.*

### S05.01.b · Percentiles cannot be added

Five steps, each measured. You add the p99 of the steps and obtain 30.9 µs. Is that the p99 of the whole path?

```output
five steps, one million messages, microseconds
step         p50     p99
receive      2.0     8.1
decode       0.6     1.2
book         0.9     2.9
signal       2.5    12.7
send         1.5     6.0
added up     7.5    30.9
measured     8.4    19.9
```

No. Measured, it is 19.9. For the sum to be 30.9, all five steps would have to have a bad moment *at the same time*. With the median it is the other way round: 7.5 added up, 8.4 measured, because rare slow moments of *some* step occur often.

So measure the entire path, from arrival to sending, with one timestamp at the beginning and one at the end. The steps separately only tell you *where* to look.

(If the steps are slow together, for instance because the same computer is overloaded, the truth moves towards the sum. Here they are independent.)

### S05.01.c · The burst decides

Your program needs 5 µs per message. A message arrives every 10 µs on average. Half busy, so everything is fine?

```output
10 microseconds between messages on average; time from arrival to finish
work per message    evenly random: p50    p99        in bursts of 100: p50    p99
     5.0 us                   5.0   21.5                   398.6 2055.3
     2.5 us                   2.5    6.7                   144.2  549.5
     1.0 us                   1.0    2.0                    44.2  149.2
```

If the messages arrive randomly, the p99 is 21 µs. If the *same number* arrives in packets of 100, it is **2,055 µs**, a hundred times as long.

![Waiting time grows along a burst, faster for slower programs.](figures/burst.svg)

In a packet the messages come every 0.2 µs. The last one has to wait for 99 others: 99 × 4.8 = 475 µs, and longer if two packets collide. Markets behave like this: nothing for a long time, and then everything within a millisecond, exactly when it matters.

Look at the last two rows. Halving the work reduces the p99 in the burst not to half but to about a quarter. Speed is valuable in the burst, even if on *average* the computer is idle.

### S05.05.b · The stations on the way in

On Linux a packet passes these stations:

1. The **network card** writes it into a ring in memory and signals the processor (an interrupt).
2. The **kernel** unpacks it and places it into the *receive buffer* of your socket.
3. Your **program** calls `recv` and copies it.

Each station can be a bottleneck. With several processor cores there is a further question: *which* core does which step?

| Abbreviation | What it does |
|---|---|
| RSS | the card itself distributes flows over several rings and cores |
| RPS | the same in software, if the card cannot do it |
| RFS | sends the packet to the core on which *your program* is running |
| XPS | chooses the sending ring to match the core |

Packets of the same flow stay on the same core, so that they are not overtaken. So these methods help with *many* flows. A single fast feed is still processed by one core. There you need to split the feed itself, or make the program quicker.

### What a full buffer loses

If your program is busy, packets collect in the receive buffer. If it is full, the kernel throws away what arrives next. With UDP nobody tells you. Try it, inside your own computer:

```output
4,001 numbered datagrams of 100 bytes while the program is busy, one more afterwards
  receive buffer     8,192 bytes:    83 arrived, missing: [(82, 4000)]
  receive buffer    65,536 bytes:   657 arrived, missing: [(656, 4000)]
  receive buffer 4,000,000 bytes:  4002 arrived, missing: nothing
```

With 64 KB, 656 of 4,001 datagrams survive (the 657th in the table is the one sent afterwards). The program does not get an error message. It only notices the hole when the **next** message arrives: number 4001 directly after 655. If nothing came afterwards, it would not notice for a long time. That is why feeds send heartbeats in quiet times.

> [!why] A larger buffer is only a postponement
> It bridges a burst. If the program is *permanently* slower than the feed, every buffer fills up, only later, and in the meantime you trade on ever older prices. Alarm on the *age* of the oldest unread message, not just on loss.

> [!watch] Where these numbers come from
> The last table was measured on one Windows computer with its own network inside. Your operating system has different limits and may silently round the buffer size. On Linux a larger buffer must also be permitted by the system setting `net.core.rmem_max`.

### Exercises

**1.** Three independent steps each have p99 = 10 µs. Is the p99 of the sum more or less than 30 µs, and what would have to hold for exactly 30?

<details class="answer">
<summary>Solution</summary>

Less, normally. For exactly 30 all three would have to be slow at the *same* moments. That all three independent steps exceed their p99 at once has the probability 0.01³ = one in a million.

</details>

**2.** A packet contains 100 messages, 0.2 µs apart, your program needs 1 µs each. How long does the last one take from arrival to finish, if the program was idle before?

<details class="answer">
<summary>Solution</summary>

Finished at 100 × 1 = 100 µs, arrived at 99 × 0.2 = 19.8. So **80.2 µs**.

</details>

**3.** You need at most 20 µs for that last message. How fast must the program be?

<details class="answer">
<summary>Solution</summary>

100s − 19.8 ≤ 20, so s ≤ **0.398 µs**. Two and a half times faster than now, although the average load is only 10%.

</details>

**4.** Your measurement sends a message, waits for the reply, sends the next. It shows a p99 of 12 µs, but in operation it is 400. What is wrong with the measurement?

<details class="answer">
<summary>Solution</summary>

It never sends while the program is still busy, so there is never a queue. Real messages do not wait politely. Replay the *recorded arrival times*, and measure from the planned arrival, not from the moment at which you managed to send.

</details>

### The whole program

Run it with `python learn/quant/topics/S05/lab/further.py` from the project folder. Try the task on your own first.

<details class="spoiler">
<summary>Show the code</summary>

```python
"""Bursts: why the queue decides, and what a receiver with a small buffer loses. Uses the network inside this computer only."""
import socket
import struct

import numpy as np

rng = np.random.default_rng(1)
STEPS = {"receive": (2.0, 0.6), "decode": (0.6, 0.3), "book": (0.9, 0.5), "signal": (2.5, 0.7), "send": (1.5, 0.6)}
print("five steps, one million messages, microseconds")
print("step         p50     p99")
total = 0
sums = np.zeros(2)
for name, (mid, spread) in STEPS.items():
    t = mid * np.exp(spread * rng.standard_normal(1_000_000))
    q = np.quantile(t, [0.5, 0.99])
    sums += q
    total = total + t
    print(f"{name:10} {q[0]:5.1f}   {q[1]:5.1f}")
q = np.quantile(total, [0.5, 0.99])
print(f"added up   {sums[0]:5.1f}   {sums[1]:5.1f}\nmeasured   {q[0]:5.1f}   {q[1]:5.1f}")


def waits(arrive, service):
    """One worker, first come first served: time from arrival to finish."""
    done = np.empty(len(arrive))
    free = 0.0
    for i, (a, s) in enumerate(zip(arrive.tolist(), service.tolist())):
        free = max(free, a) + s
        done[i] = free - a
    return done


n = 200_000
quiet = np.cumsum(rng.exponential(10.0, n))                 # one message every 10 microseconds on average
packs = np.repeat(np.cumsum(rng.exponential(1000.0, n // 100)), 100) + np.tile(np.arange(100) * 0.2, n // 100)
packs = np.sort(packs)                                      # the same number, but in packets of 100
print("\n10 microseconds between messages on average; time from arrival to finish")
print("work per message    evenly random: p50    p99        in bursts of 100: p50    p99")
for s in (5.0, 2.5, 1.0):
    a, b = waits(quiet, np.full(n, s)), waits(packs, np.full(n, s))
    print(f"{s:8} us        {np.quantile(a, .5):14.1f} {np.quantile(a, .99):6.1f}   {np.quantile(b, .5):21.1f} {np.quantile(b, .99):6.1f}")


def burst(buffer, count=4000):
    """The program is busy while a burst of numbered datagrams arrives. What is still there afterwards?"""
    rx = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    rx.setsockopt(socket.SOL_SOCKET, socket.SO_RCVBUF, buffer)
    rx.bind(("127.0.0.1", 0))
    rx.settimeout(0.3)
    tx = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    for i in range(count):
        tx.sendto(struct.pack(">Q", i) + bytes(92), rx.getsockname())
    tx.sendto(struct.pack(">Q", count) + bytes(92), rx.getsockname())
    seen = []
    try:
        while True:                                         # now it reads
            seen.append(struct.unpack(">Q", rx.recv(256)[:8])[0])
            if len(seen) == 1:
                tx.sendto(struct.pack(">Q", count + 1) + bytes(92), rx.getsockname())   # the first message after the burst
    except TimeoutError:
        pass
    rx.close()
    tx.close()
    return seen, [(a + 1, b - 1) for a, b in zip([-1] + seen, seen) if b != a + 1]


print("\n4,001 numbered datagrams of 100 bytes while the program is busy, one more afterwards")
for buffer in (8_192, 65_536, 4_000_000):
    seen, gaps = burst(buffer)
    print(f"  receive buffer {buffer:>9,} bytes: {len(seen):5} arrived, missing: {gaps or 'nothing'}")
```

</details>

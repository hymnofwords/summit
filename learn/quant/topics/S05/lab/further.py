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

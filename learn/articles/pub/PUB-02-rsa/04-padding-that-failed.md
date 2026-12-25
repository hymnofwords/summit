---
id: PUB-02.04
title: "Padding that failed: PKCS#1 v1.5"
level: L6
hard: true
prereqs: [PUB-02.03]
cues: ["Bleichenbacher attack", "PKCS1 v1.5", "million message attack", "padding oracle RSA"]
---

The old format is: `00 02 (random non-zero bytes) 00 message`. A server that says whether a decryption **starts with 00 02** is an oracle. Each yes tells the attacker that $s \cdot m \bmod n$ lies in a narrow range, and repeated questions shrink the range to one value. Bleichenbacher showed it in 1998 against TLS servers, needing about a million queries. It keeps returning through timing differences and new error paths.

#### Example: the attack on a toy key

```python
p, q, e = 1000000000039, 1000000000061, 65537
n = p * q
d = pow(e, -1, (p - 1) * (q - 1))
k = (n.bit_length() + 7) // 8
B = 1 << 8 * (k - 2)
calls = 0

def oracle(c):
    global calls
    calls += 1
    return 2 * B <= pow(c, d, n) < 3 * B

def ceil(a, b):
    return -(-a // b)

m = 2 * B + 123456789012345 % B
c = pow(m, e, n)
ok = lambda s: oracle(c * pow(s, e, n) % n)
M = [(2 * B, 3 * B - 1)]
s = ceil(n, 3 * B)
while not ok(s):
    s += 1
while True:
    new = set()
    for a, b in M:
        for r in range(ceil(a * s - 3 * B + 1, n), (b * s - 2 * B) // n + 1):
            lo, hi = max(a, ceil(2 * B + r * n, s)), min(b, (3 * B - 1 + r * n) // s)
            if lo <= hi:
                new.add((lo, hi))
    M = list(new)
    if len(M) == 1 and M[0][0] == M[0][1]:
        break
    if len(M) > 1:
        s += 1
        while not ok(s):
            s += 1
    else:
        a, b = M[0]
        r = ceil(2 * (b * s - 2 * B), n)
        done = False
        while not done:
            for t in range(ceil(2 * B + r * n, b), (3 * B - 1 + r * n) // a + 1):
                if ok(t):
                    s, done = t, True
                    break
            r += 1
print(M[0][0] == m, calls > 100)
```

```output
True True
```

The private key was never touched.

> [!watch] Returning a different error for bad padding
> Any difference, including time, is an oracle.

> [!watch] New designs with v1.5 encryption
> Use OAEP or a KEM.

### Check yourself

<details class="answer">
<summary>What does one "yes" tell the attacker?</summary>

That the product lands in the range that starts with 00 02.
</details>

<details class="answer">
<summary>Does a longer key stop it?</summary>

No.
</details>

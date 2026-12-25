---
id: KEY-06.03
title: "One-time passwords"
level: L3
hard: false
prereqs: [KEY-06.02]
cues: ["S/KEY", "HOTP", "TOTP", "authenticator app", "clock drift"]
---

**S/KEY** used a hash chain backwards: the server stores $H^n(s)$, you reveal $H^{n-1}(s)$, which it checks and keeps. **HOTP** is a truncated HMAC of a counter; **TOTP** uses the time divided into 30-second steps. Servers allow a step or so of clock drift.

A code typed into a fake page can be relayed within its lifetime, so these stop password reuse and not phishing.

#### Example: TOTP, checked against RFC 6238

```python
import hmac, hashlib, struct
def totp(secret, t, digits=8, step=30):
    mac = hmac.new(secret, struct.pack('>Q', t // step), hashlib.sha1).digest()
    off = mac[-1] & 15
    code = struct.unpack('>I', mac[off:off + 4])[0] & 0x7FFFFFFF
    return str(code % 10**digits).zfill(digits)

print(totp(b'12345678901234567890', 59))

H = lambda x: hashlib.sha256(x).digest()
chain = [b'seed']
for _ in range(5):
    chain.append(H(chain[-1]))
server = chain[5]
print(H(chain[4]) == server, H(chain[3]) == server)
```

```output
94287082
True False
```

The first line matches the published 94287082. Your phone app does the same with 6 digits.

> [!watch] Treating TOTP as phishing-proof
> It is not.

### Check yourself

<details class="answer">
<summary>What must both sides share for TOTP?</summary>

The secret and a roughly correct clock.
</details>

<details class="answer">
<summary>Why can S/KEY's server store be leaked safely?</summary>

It holds only a hash, which does not give the next password.
</details>

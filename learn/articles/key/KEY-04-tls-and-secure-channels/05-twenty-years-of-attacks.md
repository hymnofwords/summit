---
id: KEY-04.05
title: "Twenty years of attacks"
level: L6
hard: false
prereqs: [KEY-04.04]
cues: ["BEAST", "CRIME", "Lucky 13", "Heartbleed", "POODLE", "FREAK", "DROWN", "ROBOT"]
---

| attack | pattern |
|---|---|
| BEAST | predictable CBC IV |
| CRIME | compression length leaks secrets |
| Lucky 13 | timing of CBC padding checks |
| Heartbleed | missing bounds check in one library |
| POODLE | fallback to SSL 3 padding |
| FREAK, Logjam | forced weak "export" keys |
| DROWN | an old SSL 2 server sharing the key |
| ROBOT | RSA padding oracle again |

TLS 1.3 removed compression, CBC suites, RSA key transport and export options.

#### Example: compression leaks a cookie

```python
import zlib, string
secret = b'cookie=7QX'
def size(guess):
    return len(zlib.compress(b'GET /' + guess + b' HTTP ' + secret, 9))

known = b'cookie='
for _ in range(3):
    scores = {c: size(known + c.encode() + b'{}{}') - size(known + b'{}' + c.encode() + b'{}') for c in string.ascii_uppercase + string.digits}
    known += min(scores, key=scores.get).encode()
print(known)
print(size(b'cookie=7QX') < size(b'cookie=ZJK'))
```

```output
b'cookie=7QX'
True
```

The attacker controls part of the request and watches only the length. A right guess compresses better. Real attacks need care with ties.

> [!watch] Compressing secrets with attacker-chosen text
> Length is visible through encryption.

### Check yourself

<details class="answer">
<summary>Which attack was a coding bug, not a protocol flaw?</summary>

Heartbleed.
</details>

<details class="answer">
<summary>What did TLS 1.3 remove against CRIME?</summary>

Compression.
</details>

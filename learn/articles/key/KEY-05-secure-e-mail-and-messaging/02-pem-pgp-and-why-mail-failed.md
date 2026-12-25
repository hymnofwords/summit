---
id: KEY-05.02
title: "PEM, PGP and why encrypted e-mail failed"
level: L4
hard: false
prereqs: [KEY-05.01]
cues: ["PGP", "PEM", "S/MIME", "web of trust", "EFAIL"]
---

**PEM** was an internet standard with a central certificate hierarchy that never took off. **MSP** was a military equivalent. **PGP** (Phil Zimmermann, 1991) replaced authorities with a **web of trust**: users sign each other's keys. **S/MIME** uses certificates.

Why it failed for most people: hard key discovery, users must manage keys, subject lines and headers stay visible, one stolen key opens **all** old mail, and a receiver can forward your signed letter to someone else (**surreptitious forwarding**). The 2018 EFAIL attacks showed mail programs leaking decrypted text. For private talk, use a modern messenger; for files, a tool such as age.

#### Example: forward a signed letter

```python
import hashlib
def sign(body):
    return body, 'ann:' + hashlib.sha256(body.encode()).hexdigest()[:8]

letter = sign('I am leaving the company.')
def looks_genuine(msg):
    body, sig = msg
    return sig == sign(body)[1]

print('to carol, from bob:', looks_genuine(letter))
print('carol' in letter[0].lower())
```

```output
to carol, from bob: True
False
```

Carol sees a valid signature and may think it was written to her, because it names nobody. (The toy "signature" shows the structure only.)

> [!watch] Signed letters with no recipient inside
> They can be re-sent.

### Check yourself

<details class="answer">
<summary>What is a web of trust?</summary>

Users vouching for each other's keys.
</details>

<details class="answer">
<summary>Does PGP hide the subject line?</summary>

Traditionally no.
</details>

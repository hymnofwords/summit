---
id: HSH-03.01
title: "Cookies that cannot be edited"
level: L3
hard: false
prereqs: []
cues: ["signed cookie", "HMAC cookie", "tamper proof data", "MAC vs signature"]
---

A server hands your browser "user=ann" and later trusts what comes back. You can edit it. So the server attaches a **tag** $T = MAC(K, message)$, keeps $K$ to itself, and on return recomputes the tag and rejects mismatches.

The MAC hides nothing: the value is still readable. And since verifying needs the same key, anyone who can check can also create.

#### Example

```python
import hmac, hashlib
KEY = b'server-only-secret'
def issue(v):
    return v + '.' + hmac.new(KEY, v.encode(), hashlib.sha256).hexdigest()[:32]

def read(cookie):
    v, tag = cookie.rsplit('.', 1)
    return v if hmac.compare_digest(issue(v).rsplit('.', 1)[1], tag) else 'rejected'

c = issue('user=ann')
print(read(c))
print(read(c.replace('ann', 'root')))
```

```output
user=ann
rejected
```

The key is written in the code only for the demo. Real keys are random and kept out of source.

> [!watch] Using a plain hash instead of a MAC
> Anyone can compute a hash of their edited value.

### Check yourself

<details class="answer">
<summary>Does a MAC keep the message secret?</summary>

No.
</details>

<details class="answer">
<summary>Why is it not a signature?</summary>

Both holders of the key could have produced it.
</details>

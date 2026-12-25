---
id: KEY-01.05
title: "Public keys need managing too"
level: L4
hard: false
prereqs: [KEY-01.04]
cues: ["public key distribution", "web of trust", "certificate authority", "trust anchor"]
---

A public key need not be secret, but it must be **the right one**. Ways to learn that:

| method | trust rests on |
|---|---|
| hand it over in person | your eyes |
| certificate authority | the authority and your list of roots |
| web of trust | people you know vouching |
| trust on first use | nobody having interfered the first time |
| key transparency log | public records that are watched |

The private half needs the same care as any secret, plus a way to announce that it is revoked.

#### Example: what must be trusted

```python
signed_by = {'invoice': 'ann', 'ann': 'company-ca', 'company-ca': 'root'}
trusted = {'root'}
def path(item):
    steps = [item]
    while steps[-1] not in trusted:
        if steps[-1] not in signed_by:
            return None
        steps.append(signed_by[steps[-1]])
    return steps

print(path('invoice'))
print(path('letter'))
```

```output
['invoice', 'ann', 'company-ca', 'root']
None
```

Each arrow is a signature to check, and the last name is something you accepted beforehand.

> [!watch] Downloading a key from the same page as the file
> Whoever replaces one replaces both.

### Check yourself

<details class="answer">
<summary>What is a trust anchor?</summary>

A key accepted without further proof.
</details>

<details class="answer">
<summary>Must a public key be kept secret?</summary>

No, but it must be authentic.
</details>

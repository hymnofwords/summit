---
id: KEY-03.02
title: "Chains, roots and mistakes"
level: L4
hard: false
prereqs: [KEY-03.01]
cues: ["certificate chain validation", "root store", "intermediate CA", "mis-issuance", "DigiNotar"]
---

The browser builds a path from the site's certificate through **intermediates** to a **root** in its store. At each step it checks the signature, dates, names, and that the signer is allowed to sign.

Operating systems and browser makers choose the roots, so any one of them can vouch for any name. Failures have been serious: **DigiNotar** was broken into in 2011, issued false certificates and was removed. In 2002 a browser bug ignored basic constraints, letting any site certificate sign others.

#### Example: run a tiny authority

```python
import hashlib
def key(p, q):
    n = p * q
    return n, pow(65537, -1, (p - 1) * (q - 1))

root = key(2**521 - 1, 2**607 - 1)
inter = key(2**1279 - 1, 2**89 - 1)
H = lambda b: int.from_bytes(hashlib.sha256(b).digest(), 'big')

def cert(name, is_ca, signer):
    body = f'{name}|{is_ca}'.encode()
    return body, pow(H(body), signer[1], signer[0])

def check(chain, root_n):
    signer_n, keys = root_n, {'inter': inter[0]}
    for i, (body, sig) in enumerate(chain):
        name, is_ca = body.decode().split('|')
        if pow(sig, 65537, signer_n) != H(body):
            return 'bad signature'
        if i < len(chain) - 1 and is_ca != 'True':
            return name + ' may not sign'
        signer_n = keys.get(name)
    return 'ok'

good = [cert('inter', True, root), cert('shop.example', False, inter)]
bad = [cert('inter', False, root), cert('bank.example', False, inter)]
print(check(good, root[0]))
print(check(bad, root[0]))
```

```output
ok
inter may not sign
```

These keys are built from famous primes and protect nothing.

> [!watch] Turning certificate checks off to fix an error
> That accepts any attacker.

### Check yourself

<details class="answer">
<summary>What stops a site certificate signing others?</summary>

Basic constraints.
</details>

<details class="answer">
<summary>What is a root store?</summary>

The list of authorities a system trusts.
</details>

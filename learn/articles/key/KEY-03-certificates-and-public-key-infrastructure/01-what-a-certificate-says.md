---
id: KEY-03.01
title: "What a certificate says"
level: L3
hard: false
prereqs: []
cues: ["X.509 fields", "DER encoding", "PEM file", "subject alternative name"]
---

An X.509 certificate holds: serial number, issuer, validity dates, subject, the subject's public key, **extensions**, and the issuer's signature over all of it. The important extensions are **subject alternative name** (the domain names), **basic constraints** (may it sign certificates?) and **key usage**.

It is written in **DER**, a binary form of tag, length, value. A **PEM** file is the same bytes in base64 between BEGIN and END lines.

#### Example: decode tag, length, value

```python
import base64
der = bytes.fromhex('300b020105' '0c03416e6e' '0101ff')
def walk(data, depth=0):
    while data:
        tag, n, rest = data[0], data[1], data[2:]
        value, data = rest[:n], rest[n:]
        print('  ' * depth + f'tag {tag:#04x} length {n}', '' if tag == 0x30 else value)
        if tag == 0x30:
            walk(value, depth + 1)

walk(der)
print(base64.b64encode(der).decode())
```

```output
tag 0x30 length 11 
  tag 0x02 length 1 b'\x05'
  tag 0x0c length 3 b'Ann'
  tag 0x01 length 1 b'\xff'
MAsCAQUMA0FubgEB/w==
```

A sequence containing a number, a name and a true/false value. Real certificates are the same idea, nested deeper, with longer length forms.

> [!watch] Matching the old "common name" field
> Names belong in subject alternative name.

### Check yourself

<details class="answer">
<summary>Who signs a certificate?</summary>

The issuer.
</details>

<details class="answer">
<summary>What is PEM?</summary>

Base64 text of the binary form.
</details>

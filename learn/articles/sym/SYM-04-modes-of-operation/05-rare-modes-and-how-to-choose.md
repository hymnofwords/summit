---
id: SYM-04.05
title: "Rare modes, interleaving and how to choose"
level: L4
hard: false
prereqs: []
cues: ["PCBC", "Kerberos mode", "CBC checksum", "interleaving", "which mode should I use"]
---

You may meet these in old systems.

| mode | idea | note |
|---|---|---|
| **BC** | XOR input with all earlier ciphertext | one error spoils the rest |
| **PCBC** | XOR with previous plaintext and ciphertext | used in Kerberos 4; swapping two blocks goes unnoticed later on |
| **CBC with checksum** | XOR a running sum into the last block | weak integrity |
| **OFB with non-linear function** | the key changes every block | slow with costly key setup |
| **PBC, PFB, CBCPD** | plaintext feedback variants | oddities |

**Interleaving** runs several independent chains so hardware can work in parallel.

#### Example: PCBC does not notice a swap

```python
def E(x):
    return (x * 77 + 19) % 65536
def D(y):
    return (y - 19) * pow(77, -1, 65536) % 65536

def pcbc(blocks, iv=4242):
    out, feed = [], iv
    for p in blocks:
        c = E(p ^ feed)
        out.append(c)
        feed = p ^ c
    return out

def un(blocks, iv=4242):
    out, feed = [], iv
    for c in blocks:
        p = D(c) ^ feed
        out.append(p)
        feed = p ^ c
    return out

pt = [11, 22, 33, 44, 55]
ct = pcbc(pt)
ct[1], ct[2] = ct[2], ct[1]
print(un(ct)[3:] == pt[3:], un(ct)[1:3] != pt[1:3])
```

```output
True True
```

**Choosing today:** use an authenticated mode, AES-GCM or ChaCha20-Poly1305. Plain modes are parts inside those, or legacy. A draft NIST publication in December 2026 limits ECB to cases other standards allow.

> [!watch] Using an error-spreading mode as an integrity check
> Use a real message seal.

### Check yourself

<details class="answer">
<summary>Which mode did Kerberos 4 use?</summary>

PCBC.
</details>

<details class="answer">
<summary>Default choice for new messages?</summary>

An authenticated mode.
</details>

---
id: KEY-04.06
title: "Other channels and the Noise framework"
level: L6
hard: false
prereqs: [KEY-04.05]
cues: ["SSH", "WPA3", "WireGuard", "QUIC", "Noise protocol framework", "handshake patterns"]
---

- **SSH:** remote login; host keys trusted on first use.
- **WPA3:** Wi-Fi; a password-authenticated exchange (SAE) resists offline guessing.
- **WireGuard:** a small VPN built on the Noise framework with fixed modern algorithms.
- **QUIC:** transport over UDP with TLS 1.3 built in; carries HTTP/3.

**Noise** describes handshakes in a small language. In the pattern **XX** both sides send their long-term keys during the handshake; in **IK** the initiator already knows the responder's key. Each letter and token tells you what is authenticated and when.

#### Example: mix every exchange into one chain

```python
import hashlib
p, g = 2**127 - 1, 3
def mix(chain, value):
    return hashlib.sha256(chain + value.to_bytes(16, 'big')).digest()

s_a, s_b, e_a, e_b = 1111, 2222, 3333, 4444
pub = lambda x: pow(g, x, p)
def chain(shares):
    c = b'Noise-like XX'
    for v in shares:
        c = mix(c, v)
    return c

alice = chain([pow(pub(e_b), e_a, p), pow(pub(s_b), e_a, p), pow(pub(e_b), s_a, p)])
bob = chain([pow(pub(e_a), e_b, p), pow(pub(e_a), s_b, p), pow(pub(s_a), e_b, p)])
print(alice == bob)
```

```output
True
```

Temporary with temporary gives forward secrecy; each mix with a long-term key proves one side. A real Noise build also hashes the transcript and encrypts the static keys.

> [!watch] Inventing a new pattern
> Pick a published one and keep to it.

### Check yourself

<details class="answer">
<summary>What does SSH rely on at first contact?</summary>

Trust on first use.
</details>

<details class="answer">
<summary>Which VPN uses Noise?</summary>

WireGuard.
</details>

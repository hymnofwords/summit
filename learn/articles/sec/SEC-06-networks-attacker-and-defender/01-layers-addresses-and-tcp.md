---
id: SEC-06.01
title: "Layers, addresses and TCP"
level: L3
hard: false
prereqs: []
cues: ["OSI model", "data link layer", "MAC address", "TCP three way handshake", "TCP flags"]
---

The **OSI model** names seven layers: physical, data link, network, transport, session, presentation, application. A **MAC address** identifies a network card on the local link and can be changed by software, so it is **no proof** of identity. **TCP** opens with SYN, SYN-ACK, ACK; FIN closes politely; RST aborts.

A SYN with no final ACK leaves the server waiting. A flood of them used up that waiting space until **SYN cookies** let servers hold no state.

#### Example: a toy half-open table

```python
limit, half_open = 4, set()
def syn(source):
    if len(half_open) >= limit:
        return 'refused'
    half_open.add(source)
    return 'waiting'

for s in ['f1', 'f2', 'f3', 'f4', 'honest']:
    print(s, syn(s))
```

```output
f1 waiting
f2 waiting
f3 waiting
f4 waiting
honest refused
```

> [!watch] Allow-listing by MAC address
> Anyone who sees an allowed one can copy it.

### Check yourself

<details class="answer">
<summary>Name the three handshake messages.</summary>

SYN, SYN-ACK, ACK.
</details>

<details class="answer">
<summary>At which layer is a MAC address?</summary>

Data link.
</details>

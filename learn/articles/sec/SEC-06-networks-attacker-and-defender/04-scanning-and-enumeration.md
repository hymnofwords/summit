---
id: SEC-06.04
title: "Scanning and enumeration"
level: L3
hard: false
prereqs: [SEC-06.03]
cues: ["Nmap", "port scan", "banner grabbing", "service detection", "attack surface"]
---

A **scan** finds live hosts and open ports; **enumeration** asks what runs there. A greeting text (**banner**) often gives product and version. **Nmap** is the usual tool. A port answers *open*, *closed* (refused) or *filtered* (silence). Defenders scan their own ranges and compare with the list of what should be there.

#### Example: scan your own machine

```python
import socket
server = socket.socket()
server.bind(('127.0.0.1', 0))
server.listen()
mine = server.getsockname()[1]

def is_open(port):
    s = socket.socket()
    s.settimeout(1)
    try:
        return s.connect_ex(('127.0.0.1', port)) == 0
    finally:
        s.close()

print(is_open(mine))
server.close()
print(is_open(mine))
```

```output
True
False
```

> [!watch] Scanning addresses you do not control
> It may be unlawful and will be logged.

### Check yourself

<details class="answer">
<summary>What does "filtered" suggest?</summary>

A firewall is dropping the probes.
</details>

<details class="answer">
<summary>Why hide version banners?</summary>

It helps a little, but patching is what matters.
</details>

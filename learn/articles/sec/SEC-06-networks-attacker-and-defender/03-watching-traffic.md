---
id: SEC-06.03
title: "Watching traffic"
level: L3
hard: false
prereqs: []
cues: ["packet sniffing", "Wireshark", "tcpdump", "capture filter", "promiscuous mode", "monitor mode"]
---

A **sniffer** records frames; **Wireshark** decodes and filters them. On a switched network you normally see your own traffic and broadcasts; more needs a mirror port or a tap. Encrypted traffic still shows addresses, sizes, times and often server names. Capture only with permission: captures hold private data.

Useful display filters: `dns`, `tcp.flags.syn == 1 && tcp.flags.ack == 0`, `ip.addr == 10.0.0.5`, `http`.

#### Example: spot the odd one in a log

```python
from collections import Counter
dns = ['mail.example', 'intranet.example'] * 3 + [f'{i:04x}ab9f.tunnel.test' for i in range(40)]
suffix = Counter('.'.join(name.split('.')[-2:]) for name in set(dns))
print(suffix.most_common(1))
```

```output
[('tunnel.test', 40)]
```

Forty different names under one domain suggests data being smuggled through DNS.

> [!watch] Sharing a capture file as it is
> It may contain passwords and cookies.

### Check yourself

<details class="answer">
<summary>Does TLS hide who you talk to?</summary>

Not the addresses.
</details>

<details class="answer">
<summary>Why many unique subdomains?</summary>

Each name can carry a piece of data.
</details>

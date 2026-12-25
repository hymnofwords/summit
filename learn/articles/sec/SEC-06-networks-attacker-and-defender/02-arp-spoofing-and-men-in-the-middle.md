---
id: SEC-06.02
title: "ARP, spoofing and men in the middle"
level: L4
hard: false
prereqs: [SEC-06.01]
cues: ["address resolution protocol", "ARP spoofing", "ARP poisoning", "dynamic ARP inspection"]
---

**ARP** asks "who has this IP address?" on the local network, and believes whoever answers, even unasked. An attacker on the same segment can claim to be the router and sit **in the middle**. Defences: switches that check ARP against known leases (**dynamic ARP inspection**), separate segments, and, above all, **authenticated encryption** (TLS, VPN) so the middle sees little and cannot alter it.

#### Example: watch a table change

```python
table, changes = {}, []
def reply(ip, mac):
    if ip in table and table[ip] != mac:
        changes.append((ip, table[ip], mac))
    table[ip] = mac

reply('10.0.0.1', 'aa:aa')
reply('10.0.0.7', 'bb:bb')
reply('10.0.0.1', 'bb:bb')
print(table['10.0.0.1'], changes)
```

```output
bb:bb [('10.0.0.1', 'aa:aa', 'bb:bb')]
```

The router's address moved to another host's card. That is the alarm a monitor raises.

> [!watch] "It is only the office network"
> Any compromised device on it can do this.

### Check yourself

<details class="answer">
<summary>Why does ARP allow spoofing?</summary>

Replies are not authenticated.
</details>

<details class="answer">
<summary>What protects content even if traffic is redirected?</summary>

End-to-end authenticated encryption.
</details>

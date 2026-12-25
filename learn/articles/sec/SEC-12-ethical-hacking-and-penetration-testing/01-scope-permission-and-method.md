---
id: SEC-12.01
title: "Scope, permission and method"
level: L3
hard: false
prereqs: []
cues: ["rules of engagement", "black box", "white box", "NIST SP 800-115", "methodology", "unethical hacking"]
---

Agree in writing: targets, dates, allowed techniques, excluded systems, contacts, how data is handled. **Black box** testers get little information, **white box** testers get design and code, **grey box** in between. Methods such as NIST SP 800-115 and PTES give the order: planning, discovery, attack, reporting. Without permission the same actions are crimes, whatever the motive.

#### Example: a scope check before every action

```python
import ipaddress
scope = [ipaddress.ip_network('192.168.56.0/24')]
excluded = {ipaddress.ip_address('192.168.56.10')}
def in_scope(target):
    a = ipaddress.ip_address(target)
    return a not in excluded and any(a in n for n in scope)

for t in ['192.168.56.20', '192.168.56.10', '8.8.8.8']:
    print(t, in_scope(t))
```

```output
192.168.56.20 True
192.168.56.10 False
8.8.8.8 False
```

> [!watch] Testing a supplier's system through your client's permission
> The client cannot give what it does not own.

### Check yourself

<details class="answer">
<summary>What should happen on finding signs of a real intruder?</summary>

Stop and tell the contact at once.
</details>

<details class="answer">
<summary>Which approach gets the source code?</summary>

White box.
</details>

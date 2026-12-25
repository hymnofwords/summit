---
id: SEC-09.02
title: "Firewalls and access control"
level: L3
hard: false
prereqs: [SEC-09.01]
cues: ["packet filter", "stateful firewall", "next generation firewall", "egress filtering", "default deny"]
---

A **packet filter** checks addresses and ports; a **stateful** firewall also tracks connections so replies are allowed; an **application-aware** one inspects content. Rules run in order, first match wins, and the last rule denies. Filter **outgoing** traffic too: it stops malware phoning home.

#### Example: first match wins

```python
rules = [('allow', 'any', 443), ('allow', '10.0.0.', 22), ('deny', 'any', None)]
def decide(source, port):
    for action, src, p in rules:
        if (src == 'any' or source.startswith(src)) and p in (None, port):
            return action

print(decide('203.0.113.5', 443), decide('203.0.113.5', 22), decide('10.0.0.4', 22))
rules.insert(0, ('allow', 'any', None))
print(decide('203.0.113.5', 22))
```

```output
allow deny allow
allow
```

One broad rule on top made every later rule pointless.

> [!watch] Temporary "allow any" rules
> Give each rule an owner and an end date.

### Check yourself

<details class="answer">
<summary>What should the final rule do?</summary>

Deny.
</details>

<details class="answer">
<summary>What does stateful add?</summary>

It knows which packets belong to an existing connection.
</details>

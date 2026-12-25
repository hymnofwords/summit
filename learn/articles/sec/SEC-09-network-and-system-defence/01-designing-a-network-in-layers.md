---
id: SEC-09.01
title: "Designing a network in layers"
level: L3
hard: false
prereqs: []
cues: ["segmentation", "DMZ", "VLAN", "zero trust", "secure network architecture"]
---

Group by trust and purpose: public-facing servers in a **DMZ**, staff, servers, guests, devices such as cameras. Traffic between groups passes a rule. Put management interfaces on their own segment. **Zero trust** adds that being inside the network grants nothing on its own.

#### Example: what can a camera reach?

```python
allow = {('internet', 'dmz'), ('dmz', 'database'), ('staff', 'dmz'), ('staff', 'internet'), ('cameras', 'recorder')}
def reach(start):
    seen, todo = set(), [start]
    while todo:
        here = todo.pop()
        for a, b in allow:
            if a == here and b not in seen:
                seen.add(b)
                todo.append(b)
    return sorted(seen)

print(reach('cameras'))
print(reach('internet'))
```

```output
['recorder']
['database', 'dmz']
```

The internet reaches the database **through** the web server. So that server and that rule deserve care.

> [!watch] A flat network
> One infected laptop reaches everything.

### Check yourself

<details class="answer">
<summary>What goes in a DMZ?</summary>

Services the public must reach.
</details>

<details class="answer">
<summary>Why separate cameras and printers?</summary>

They are rarely patched.
</details>

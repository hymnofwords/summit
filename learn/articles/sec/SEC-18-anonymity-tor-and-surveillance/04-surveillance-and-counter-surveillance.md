---
id: SEC-18.04
title: "Surveillance and counter-surveillance"
level: L3
hard: false
prereqs: [SEC-18.03]
cues: ["surveillance", "stalkerware", "trackers", "location", "threat model", "metadata"]
---

Sources: phone location, network logs, cameras, payment records, apps and bought data. Personal counter-measures start with a **threat model**: who, why, what they can do. Check app permissions, account sessions, unknown trackers (phones warn of some), and shared accounts. If an abusive partner may be watching, removing spyware can alert them: get help from a support service first, using a safe device.

#### Example: review signed-in devices

```python
mine = {'my phone', 'my laptop'}
sessions = [('my phone', 'Delhi'), ('my laptop', 'Delhi'), ('unknown tablet', 'Delhi')]
print([s for s in sessions if s[0] not in mine])
```

```output
[('unknown tablet', 'Delhi')]
```

> [!watch] Every defence at once, with no threat in mind
> It is tiring and gets abandoned.

### Check yourself

<details class="answer">
<summary>What comes first?</summary>

Deciding who you are protecting against.
</details>

<details class="answer">
<summary>Why care before removing stalkerware?</summary>

It can warn the abuser and raise the danger.
</details>

---
id: SEC-12.05
title: "Red, blue and purple teams"
level: L3
hard: false
prereqs: []
cues: ["red team", "blue team", "purple team", "deception", "honeypot"]
---

A **penetration test** looks for as many flaws as possible in a set scope. A **red team** pursues a goal quietly, as a real adversary would, to test detection and response. The **blue team** defends. **Purple** work has both share results. **Deception** (honeypots, fake credentials) gives defenders cheap, reliable alarms.

#### Example: a canary account

```python
canaries = {'backup_admin_old'}
def on_login(user):
    return 'ALERT: nobody should ever use this account' if user in canaries else 'ok'

print(on_login('ann'))
print(on_login('backup_admin_old'))
```

```output
ok
ALERT: nobody should ever use this account
```

> [!watch] A red team with no agreed stop rule
> Someone must be able to call it off.

### Check yourself

<details class="answer">
<summary>What does a red team mainly test?</summary>

Detection and response.
</details>

<details class="answer">
<summary>Why are honeypot alerts reliable?</summary>

Legitimate work never touches them.
</details>

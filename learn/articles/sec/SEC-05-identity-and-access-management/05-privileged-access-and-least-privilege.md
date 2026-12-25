---
id: SEC-05.05
title: "Privileged access and least privilege"
level: L4
hard: false
prereqs: [SEC-05.04]
cues: ["PAM", "administrator", "just in time", "break glass", "secrets", "zero trust"]
---

**Privileged** accounts can change systems, so attackers want them. Keep separate admin accounts, grant rights **just in time** and let them expire, store credentials in a vault, record sessions, and keep a sealed **break-glass** account for emergencies, with an alarm on use. **Zero trust** means every request is checked, wherever it comes from.

#### Example: rights that expire

```python
grants = {}
def grant(user, right, now, minutes):
    grants[user, right] = now + minutes

def has(user, right, now):
    return now < grants.get((user, right), 0)

grant('dev1', 'db-admin', now=0, minutes=60)
print(has('dev1', 'db-admin', 30), has('dev1', 'db-admin', 90))
```

```output
True False
```

> [!watch] Reading email on the admin account
> One bad attachment then has every right.

### Check yourself

<details class="answer">
<summary>What is least privilege?</summary>

Only the rights the task needs, only while it needs them.
</details>

<details class="answer">
<summary>Why alarm a break-glass login?</summary>

Its use should be rare and always explained.
</details>

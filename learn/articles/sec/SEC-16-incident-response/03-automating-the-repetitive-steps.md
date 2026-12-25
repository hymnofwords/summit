---
id: SEC-16.03
title: "Automating the repetitive steps"
level: L4
hard: false
prereqs: [SEC-16.02]
cues: ["SOAR", "response script", "enrichment", "dry run"]
---

Scripts can gather context, open a ticket, disable an account or isolate a host in seconds (**SOAR** platforms do this). Automate the safe, frequent and well understood. Keep a **dry run** mode, log every action, require a person for destructive steps and protect the script's own credentials.

#### Example: act only with approval

```python
protected = {'admin', 'payroll-service'}
def disable(user, approved=False, dry_run=True):
    if user in protected and not approved:
        return f'{user}: needs a person'
    return f'{user}: would disable' if dry_run else f'{user}: disabled'

print(disable('carl'))
print(disable('payroll-service'))
print(disable('carl', dry_run=False))
```

```output
carl: would disable
payroll-service: needs a person
carl: disabled
```

> [!watch] A script that can lock out everyone
> Limit how many accounts it may touch at once.

### Check yourself

<details class="answer">
<summary>What does a dry run do?</summary>

Shows the actions without performing them.
</details>

<details class="answer">
<summary>Which steps suit automation first?</summary>

Gathering information.
</details>

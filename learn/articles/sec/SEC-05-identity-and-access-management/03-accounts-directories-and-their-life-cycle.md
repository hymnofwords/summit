---
id: SEC-05.03
title: "Accounts, directories and their life cycle"
level: L3
hard: false
prereqs: [SEC-05.02]
cues: ["joiner mover leaver", "directory service", "LDAP", "Active Directory", "access review", "governance"]
---

A **directory** (Active Directory, LDAP servers) holds identities and groups. Follow **joiners, movers, leavers**: create from the HR record, change rights when the job changes (and **remove** the old ones), disable on leaving. Service accounts need owners too. A regular **access review** asks each owner to confirm.

#### Example: find leftovers

```python
staff = {'ann': 'sales', 'bo': 'finance'}
accounts = {'ann': {'crm', 'ledger'}, 'bo': {'ledger'}, 'carl': {'crm'}}
needed = {'sales': {'crm'}, 'finance': {'ledger'}}
for user, rights in accounts.items():
    extra = rights - needed.get(staff.get(user), set())
    if extra:
        print(user, 'should lose', sorted(extra))
```

```output
ann should lose ['ledger']
carl should lose ['crm']
```

Ann moved and kept old access; Carl left.

> [!watch] Shared accounts
> Logs then cannot say who acted.

### Check yourself

<details class="answer">
<summary>What is commonly forgotten when someone moves?</summary>

Removing the previous rights.
</details>

<details class="answer">
<summary>What does a directory store?</summary>

Identities, groups and their attributes.
</details>

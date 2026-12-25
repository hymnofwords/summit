---
id: SEC-05.02
title: "Access control models"
level: L3
hard: false
prereqs: [SEC-05.01]
cues: ["DAC", "MAC", "RBAC", "ABAC", "access control list", "capability"]
---

- **DAC:** the owner decides (file sharing).
- **MAC:** central labels decide and owners cannot override (military levels).
- **RBAC:** permissions attach to roles, people get roles.
- **ABAC:** rules test attributes: department, device, place, time.

An **access control list** sits on the object and lists who may do what. **Default deny:** anything not allowed is refused.

#### Example: RBAC with one ABAC condition

```python
roles = {'nurse': {'read record'}, 'doctor': {'read record', 'prescribe'}}
users = {'asha': ('nurse', 'ward 3'), 'ben': ('doctor', 'ward 5')}

def allowed(user, action, ward):
    role, home = users.get(user, (None, None))
    return action in roles.get(role, set()) and home == ward

print(allowed('asha', 'read record', 'ward 3'), allowed('asha', 'prescribe', 'ward 3'))
print(allowed('ben', 'prescribe', 'ward 3'), allowed('eve', 'read record', 'ward 3'))
```

```output
True False
False False
```

> [!watch] Role explosion
> A role per person is no model at all.

### Check yourself

<details class="answer">
<summary>Who decides under DAC?</summary>

The owner of the object.
</details>

<details class="answer">
<summary>What happens to an unknown user here?</summary>

Refused by default.
</details>

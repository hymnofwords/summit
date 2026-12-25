---
id: KEY-08.03
title: "Its relatives: KryptoKnight and SESAME"
level: L4
hard: false
prereqs: []
cues: ["KryptoKnight", "SESAME", "privilege attribute certificate"]
---

**KryptoKnight** (IBM) used short messages built from hash functions in place of encryption, suited to small packets and export rules. **SESAME** (a European project) added public keys and carried a user's **roles and rights** in signed certificates, so services could decide what you may do, not only who you are.

| system | building block | extra |
|---|---|---|
| Kerberos | symmetric encryption | widely deployed |
| KryptoKnight | MACs and hashes | compact messages |
| SESAME | public keys and certificates | roles |

#### Example: authentication against authorisation

```python
ticket = {'user': 'ann', 'roles': ['reader']}
def allow(ticket, action):
    needed = {'read': 'reader', 'delete': 'admin'}[action]
    return needed in ticket['roles']

print(allow(ticket, 'read'), allow(ticket, 'delete'))
```

```output
True False
```

Knowing it is Ann is one question; what Ann may do is another.

> [!watch] Trusting roles that are not signed
> The user would write their own.

### Check yourself

<details class="answer">
<summary>Which carried roles in certificates?</summary>

SESAME.
</details>

<details class="answer">
<summary>What is authorisation?</summary>

Deciding what an identified user may do.
</details>

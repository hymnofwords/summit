---
id: SEC-07.01
title: "How a web request can be abused"
level: L3
hard: false
prereqs: []
cues: ["client side checks", "IDOR", "broken object level authorisation", "hidden fields"]
---

A request is just text. A user can edit the address, hidden fields, cookies and headers, or skip your page and call the server directly. So checks in the browser help the honest and stop nobody. The most common serious flaw is **broken access control**: the server checks that you are logged in and forgets to check that the thing is **yours**.

#### Example: the missing line

```python
invoices = {101: ('ann', 40), 102: ('bob', 900)}
def bad(user, number):
    return invoices[number]

def good(user, number):
    owner, total = invoices.get(number, (None, None))
    return (owner, total) if owner == user else 'not found'

print(bad('ann', 102))
print(good('ann', 102), good('ann', 101))
```

```output
('bob', 900)
not found ('ann', 40)
```

> [!watch] Relying on hard-to-guess numbers
> Addresses leak. Check ownership.

### Check yourself

<details class="answer">
<summary>Where must the price of an item come from?</summary>

The server's own records, never the request.
</details>

<details class="answer">
<summary>Logged in is enough. True?</summary>

No. Check permission for that object and action.
</details>

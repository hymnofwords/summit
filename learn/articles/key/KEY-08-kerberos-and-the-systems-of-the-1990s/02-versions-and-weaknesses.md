---
id: KEY-08.02
title: "Kerberos versions and weaknesses"
level: L5
hard: false
prereqs: [KEY-08.01]
cues: ["Kerberos 5", "Kerberoasting", "golden ticket", "pre-authentication", "clock skew"]
---

Version 4 used DES, a fixed encoding and the PCBC mode; version 5 has flexible encryption types, longer and renewable tickets and delegation. Both need **clocks** within a few minutes.

**Guessing:** anything encrypted with a password-derived key can be attacked offline. **Pre-authentication** stops a stranger requesting such data for any user. Defenders also watch for **Kerberoasting** (cracking service tickets of weak service passwords) and forged **golden tickets** after the centre's master key is stolen. Answers: long random service passwords, protected domain controllers, rotating the master key twice after a breach, and monitoring.

#### Example: price of a weak password, then add pre-authentication

```python
import hashlib
def key_of(pw):
    return hashlib.pbkdf2_hmac('sha256', pw.encode(), b'REALM.ann', 1000)

captured = hashlib.sha256(key_of('summer2026') + b'known header').hexdigest()
words = ['password', 'welcome1', 'summer2026', 'letmein']
print(next(w for w in words if hashlib.sha256(key_of(w) + b'known header').hexdigest() == captured))

def issue(user, proof):
    return 'data' if proof == 'proof-of-' + user else 'refused'
print(issue('ann', None))
```

```output
summer2026
refused
```

With pre-authentication a stranger gets nothing to crack; an eavesdropper on a real login still might.

> [!watch] Service accounts with short passwords
> Any user can request their tickets.

### Check yourself

<details class="answer">
<summary>Why do clocks matter?</summary>

Tickets and authenticators are checked against time.
</details>

<details class="answer">
<summary>What does pre-authentication require?</summary>

Proof of the password's key before the centre replies.
</details>

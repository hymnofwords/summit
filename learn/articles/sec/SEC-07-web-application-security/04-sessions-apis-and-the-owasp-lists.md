---
id: SEC-07.04
title: "Sessions, APIs and the OWASP lists"
level: L4
hard: false
prereqs: [SEC-07.03]
cues: ["session cookie", "JWT", "API security", "rate limiting", "OWASP API top 10", "SSRF"]
---

A **session** token must be random, sent only over HTTPS (`Secure`, `HttpOnly`, `SameSite`), expire and be ended at logout. **APIs** need the same checks as pages, plus **limits** on rate and size, and they should return only needed fields. **SSRF**: a server that fetches a user-given address can be aimed at internal services.

**OWASP Top 10, 2025:** broken access control, security misconfiguration, software supply chain failures, cryptographic failures, injection, insecure design, authentication failures, integrity failures, logging and alerting failures, mishandling of exceptional conditions. A separate **API Top 10** puts object-level authorisation first.

#### Example: a simple rate limit

```python
hits = {}
def allowed(user, now, limit=3, window=60):
    recent = [t for t in hits.get(user, []) if now - t < window]
    hits[user] = recent + [now]
    return len(recent) < limit

print([allowed('ann', t) for t in (0, 1, 2, 3, 70)])
```

```output
[True, True, True, False, True]
```

> [!watch] Returning whole database rows
> The page hides fields; the response does not.

### Check yourself

<details class="answer">
<summary>What does HttpOnly stop?</summary>

Page scripts reading the cookie.
</details>

<details class="answer">
<summary>Why limit rates?</summary>

To slow guessing and protect capacity.
</details>

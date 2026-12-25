---
id: KEY-03.03
title: "Taking trust back"
level: L4
hard: false
prereqs: [KEY-03.02]
cues: ["CRL", "OCSP", "OCSP stapling", "short lived certificates", "certificate transparency"]
---

| method | how | cost |
|---|---|---|
| **revocation list** | download a list of cancelled serials | large, can be stale |
| **online check (OCSP)** | ask the authority about one certificate | slow, tells it which sites you visit |
| **stapling** | the site attaches a fresh signed status | needs server support |
| **short lifetimes** | let certificates expire quickly | needs automation |
| **transparency logs** | every certificate is recorded publicly | detects wrong issuing |

Let's Encrypt ended OCSP in August 2025 and publishes lists. The longest allowed lifetime is 200 days since March 2026, falls to 100 days in March 2027 and to 47 days in March 2029 (checked December 2026).

#### Example: how many renewals

```python
for days in (398, 200, 100, 47):
    print(days, 'days:', 365 // days + 1, 'or more renewals a year')
```

```output
398 days: 1 or more renewals a year
200 days: 2 or more renewals a year
100 days: 4 or more renewals a year
47 days: 8 or more renewals a year
```

At 47 days nobody renews by hand. Automate with the ACME protocol.

> [!watch] Treating an unanswered revocation check as "fine"
> An attacker can block the question.

### Check yourself

<details class="answer">
<summary>What privacy cost does a live online check have?</summary>

The authority learns which site you are visiting.
</details>

<details class="answer">
<summary>What do transparency logs do?</summary>

Make wrongly issued certificates visible.
</details>

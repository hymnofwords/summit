---
id: SEC-04.02
title: "Phishing in its many forms"
level: L3
hard: false
prereqs: [SEC-04.01]
cues: ["phishing", "spear phishing", "smishing", "vishing", "quishing", "business email compromise"]
---

**Phishing:** bulk false messages. **Spear phishing:** aimed at one person with real details. **Smishing** uses text messages, **vishing** voice calls, and QR codes hide addresses. **Business email compromise** asks for payment from a real or look-alike account. Cloned voices and video make "I heard them" weak proof.

Check the true domain, read from the right. Do not follow the link; go to the site yourself.

#### Example: which site is it really?

```python
from urllib.parse import urlsplit
def real_host(url):
    return urlsplit(url).hostname

for u in ['//mybank.example.account-check.test/login', '//mybank.example@203.0.113.9/', '//mybank.example/help']:
    host = real_host(u)
    print(f'{u:48} belongs to bank: {host == "mybank.example" or host.endswith(".mybank.example")}')
```

```output
//mybank.example.account-check.test/login        belongs to bank: False
//mybank.example@203.0.113.9/                    belongs to bank: False
//mybank.example/help                            belongs to bank: True
```

> [!watch] Trusting the display name or a padlock
> Both cost an attacker nothing.

### Check yourself

<details class="answer">
<summary>Who owns bank.example.evil.test?</summary>

Whoever controls evil.test.
</details>

<details class="answer">
<summary>What should you do with a surprise payment change?</summary>

Confirm on a number you already hold.
</details>

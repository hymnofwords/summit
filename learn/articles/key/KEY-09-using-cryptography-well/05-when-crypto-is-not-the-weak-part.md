---
id: KEY-09.05
title: "When cryptography is not the weak part"
level: L3
hard: false
prereqs: []
cues: ["usable security", "human factors", "social engineering", "threat model", "responsibility"]
---

Strong mathematics in a weak system protects little. Ten everyday threats: phishing, reused passwords, unpatched software, keys in repositories, lost unencrypted devices, over-broad permissions, logs full of secrets, insiders, untested backups and confusing warnings. If a safe action is hard, people find another route: that is a design fault.

Builders carry duties: protect people's data, collect less of it, say honestly what is protected, and fix flaws when told.

#### Example: a well-encrypted product that still fails

```python
product = {'TLS 1.3': True, 'AES-GCM storage': True, 'admin password is admin123': True,
           'secrets printed in logs': True, 'no update process': True}
problems = [k for k, v in product.items() if v and k not in ('TLS 1.3', 'AES-GCM storage')]
print(len(problems), problems)
```

```output
3 ['admin password is admin123', 'secrets printed in logs', 'no update process']
```

Both cryptography boxes are ticked, and the product can be taken over in minutes.

> [!watch] Reviewing only the cryptography
> Attackers choose the easiest path.

### Check yourself

<details class="answer">
<summary>Name two threats that bypass encryption.</summary>

Phishing and a stolen administrator password.
</details>

<details class="answer">
<summary>What is one duty of a builder?</summary>

Collect no more data than needed.
</details>

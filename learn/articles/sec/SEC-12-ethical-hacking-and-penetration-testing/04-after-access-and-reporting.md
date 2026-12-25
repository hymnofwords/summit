---
id: SEC-12.04
title: "After access, and reporting"
level: L4
hard: false
prereqs: [SEC-12.03]
cues: ["post exploitation", "privilege escalation", "lateral movement", "report", "remediation", "retest"]
---

After getting in, a tester shows **impact**: could rights be raised, other machines reached, sensitive data touched? Go only as far as the scope allows, then **clean up** accounts, files and tools. The report has a plain summary for leaders, then each finding with risk, evidence, steps and a fix. **Retest** after repairs.

#### Example: order findings

```python
findings = [('verbose error page', 1, 3), ('admin panel with default password', 5, 5), ('missing security header', 1, 2), ('SQL injection in search', 5, 4)]
for name, impact, likelihood in sorted(findings, key=lambda f: -f[1] * f[2]):
    print(impact * likelihood, name)
```

```output
25 admin panel with default password
20 SQL injection in search
3 verbose error page
2 missing security header
```

> [!watch] A report that is a scanner dump
> Nobody can act on 400 unranked lines.

### Check yourself

<details class="answer">
<summary>Why clean up?</summary>

Test accounts and tools would become new weaknesses.
</details>

<details class="answer">
<summary>What does each finding need most?</summary>

A practical fix and evidence.
</details>

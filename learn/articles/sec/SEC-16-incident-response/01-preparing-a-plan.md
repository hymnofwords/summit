---
id: SEC-16.01
title: "Preparing a plan"
level: L3
hard: false
prereqs: []
cues: ["incident response plan", "CSIRT", "severity", "playbook", "tabletop exercise"]
---

Name who leads, who decides, who fixes, who speaks. Keep contacts (including legal, insurer, law enforcement) **offline** as well. Define severity levels. Write short **playbooks** for likely cases: ransomware, stolen account, lost laptop. Practise with **tabletop** exercises. NIST SP 800-61 (revision 3, 2025) ties response to the CSF functions.

#### Example: severity by rule

```python
def severity(data_exposed, service_down, spreading):
    if spreading or (data_exposed and service_down):
        return 'high'
    return 'medium' if data_exposed or service_down else 'low'

print(severity(False, False, True), severity(True, False, False), severity(False, False, False))
```

```output
high medium low
```

> [!watch] The plan stored only on the server that is encrypted
> Keep a printed copy.

### Check yourself

<details class="answer">
<summary>Why decide roles in advance?</summary>

Deciding during the crisis costs time.
</details>

<details class="answer">
<summary>What is a tabletop exercise?</summary>

Talking through a pretend incident.
</details>

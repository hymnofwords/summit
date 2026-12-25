---
id: SEC-07.05
title: "Testing your own application"
level: L4
hard: false
prereqs: [SEC-07.04]
cues: ["web application testing", "SAST", "DAST", "fuzzing", "Burp Suite", "OWASP ZAP", "Juice Shop"]
---

Walk through the application as two users and try to reach each other's data. Change every input. Use a **proxy** (OWASP ZAP, Burp Suite) to see and edit requests. **Static** tools read code; **dynamic** tools probe a running site. Practise on **OWASP Juice Shop**, a deliberately weak application, on your own machine.

#### Example: turn a finding into a test

```python
def safe_name(name):
    return name.isascii() and name.replace('-', '').replace('_', '').isalnum() and len(name) <= 30

cases = {'report-1': True, '../secret': False, 'a' * 31: False, '': False, "x' or 1": False}
print(all(safe_name(k) == want for k, want in cases.items()))
```

```output
True
```

Keep the test so the flaw cannot quietly return.

> [!watch] Trusting a clean scan
> Scanners rarely understand who should see what.

### Check yourself

<details class="answer">
<summary>Which flaws do scanners miss most?</summary>

Access-control and business-logic flaws.
</details>

<details class="answer">
<summary>Why use two test accounts?</summary>

To try crossing from one to the other.
</details>

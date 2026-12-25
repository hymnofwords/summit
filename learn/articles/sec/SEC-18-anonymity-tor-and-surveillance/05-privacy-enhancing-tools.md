---
id: SEC-18.05
title: "Privacy-enhancing tools"
level: L4
hard: false
prereqs: [SEC-18.04]
cues: ["privacy enhancing technologies", "differential privacy", "k anonymity", "anonymisation", "data protection"]
---

Protect data by **collecting less**, **encrypting**, **pseudonymising** (reversible with a key), **anonymising** (hard: records can often be re-identified), **differential privacy** (calibrated noise, so one person barely changes the answer), and computing on protected data without seeing it.

#### Example: noise that protects one person

```python
import random
random.seed(7)
def noisy_count(true, epsilon):
    return true + random.expovariate(epsilon) - random.expovariate(epsilon)

print(round(noisy_count(130, 1.0)), round(noisy_count(131, 1.0)))
print(round(sum(noisy_count(130, 1.0) for _ in range(10000)) / 10000))
```

```output
130 132
130
```

One answer does not show whether a person was included; many repeats average the noise away, so a **privacy budget** limits queries.

> [!watch] Calling data anonymous because names were removed
> Other fields can identify.

### Check yourself

<details class="answer">
<summary>Is pseudonymised data anonymous?</summary>

No.
</details>

<details class="answer">
<summary>Why limit the number of queries?</summary>

Repeats cancel the noise.
</details>

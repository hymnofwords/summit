---
id: SEC-02.02
title: "Measuring and treating risk"
level: L3
hard: false
prereqs: [SEC-02.01]
cues: ["risk matrix", "annualised loss", "risk appetite", "residual risk", "accept transfer avoid"]
---

Rate **likelihood** and **impact**, roughly (1 to 5) or in money: single loss times expected events per year. Then choose: **reduce** it with controls, **transfer** part of it (insurance, a supplier), **avoid** it (stop the activity) or **accept** it, in writing, by someone with the authority. What is left is **residual risk**. Keep a **risk register** with an owner per line.

#### Example: is the control worth it?

```python
risks = {'ransomware': (80000, 0.2, 3000, 0.05), 'laptop theft': (4000, 0.5, 300, 0.1), 'site defaced': (2000, 0.1, 1500, 0.02)}
for name, (loss, rate, cost, after) in risks.items():
    saved = loss * (rate - after)
    print(f'{name:13} now {loss * rate:7.0f}  saved {saved:7.0f}  cost {cost:5}  worth it: {saved > cost}')
```

```output
ransomware    now   16000  saved   12000  cost  3000  worth it: True
laptop theft  now    2000  saved    1600  cost   300  worth it: True
site defaced  now     200  saved     160  cost  1500  worth it: False
```

The numbers are guesses, so write the guesses down. They make disagreement useful.

> [!watch] False precision
> A score of 12 is not twice as bad as a score of 6.

### Check yourself

<details class="answer">
<summary>Who may accept a risk?</summary>

A named person with authority over the asset.
</details>

<details class="answer">
<summary>Does insurance remove a risk?</summary>

No. It moves some of the cost.
</details>

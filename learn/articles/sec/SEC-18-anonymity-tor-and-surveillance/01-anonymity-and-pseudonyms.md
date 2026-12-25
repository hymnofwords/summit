---
id: SEC-18.01
title: "Anonymity and pseudonyms"
level: L2
hard: false
prereqs: []
cues: ["anonymity set", "pseudonym", "browser fingerprinting", "linkability", "metadata"]
---

A **pseudonym** is a stable name not tied to your legal one; it can be linked later. Anonymity means being one of many: the **anonymity set**. Cookies, logins, **browser fingerprints**, file metadata, times and writing style shrink the set.

#### Example: a few facts identify

```python
people = [(c, b, g) for c in 'ABCDE' for b in range(1, 366) for g in 'fm']
everyone = len(people)
by_city = [p for p in people if p[0] == 'C']
by_city_day = [p for p in by_city if p[1] == 100]
print(everyone, len(by_city), len(by_city_day), len([p for p in by_city_day if p[2] == 'f']))
```

```output
3650 730 2 1
```

Three harmless facts took 3650 people to one.

> [!watch] Using one username everywhere
> It joins the accounts.

### Check yourself

<details class="answer">
<summary>What is an anonymity set?</summary>

The group you cannot be told apart from.
</details>

<details class="answer">
<summary>Does private browsing hide you from sites?</summary>

No. It mainly avoids saving history on your device.
</details>

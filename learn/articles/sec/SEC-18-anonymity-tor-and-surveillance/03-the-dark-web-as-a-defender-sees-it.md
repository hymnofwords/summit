---
id: SEC-18.03
title: "The dark web as a defender sees it"
level: L3
hard: false
prereqs: []
cues: ["dark web", "deep web", "non indexed", "leaked credentials", "dark web monitoring"]
---

The **deep web** is everything search engines do not index, such as your inbox. The **dark web** is services reachable only through tools such as Tor: it holds news mirrors and safe drops, and also markets for stolen data and crime services. Organisations care about **leaked credentials** and mentions of their name. Use reputable monitoring services; wandering there risks malware, scams and unlawful content.

#### Example: act on a leak safely

```python
import hashlib
leaked_prefixes = {hashlib.sha1(b'summer2026').hexdigest()[:10]}
def must_change(password):
    return hashlib.sha1(password.encode()).hexdigest()[:10] in leaked_prefixes

print(must_change('summer2026'), must_change('violet-anchor-pencil-mosaic'))
```

```output
True False
```

> [!watch] Buying back your own stolen data
> It pays the thief and proves nothing was deleted.

### Check yourself

<details class="answer">
<summary>Is your online banking page part of the deep web?</summary>

Yes.
</details>

<details class="answer">
<summary>What do you do about leaked passwords?</summary>

Change them and add several-factor login.
</details>

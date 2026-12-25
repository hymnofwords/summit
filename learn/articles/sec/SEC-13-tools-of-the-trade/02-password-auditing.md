---
id: SEC-13.02
title: "Password auditing"
level: L4
hard: false
prereqs: [SEC-13.01]
cues: ["John the Ripper", "hashcat", "Crunch", "wordlist", "rules", "credential stuffing"]
---

**John the Ripper** and **hashcat** test guesses against password hashes. Guesses come from **wordlists** of leaked passwords, **rules** that mutate words (capital, digit at the end) and **masks** or generators such as Crunch. Auditors use them on their own organisation's hashes, with authority, to find weak passwords. Defences: long unique passwords, memory-hard hashing, several factors, blocking known-leaked choices.

#### Example: why "Summer2026" is weak

```python
import hashlib, itertools
words = ['password', 'summer', 'welcome']
def rules(w):
    for base in (w, w.capitalize()):
        yield base
        for n in itertools.chain(range(10), range(2020, 2027)):
            yield f'{base}{n}'

target = hashlib.sha256(b'Summer2026').hexdigest()
tries = 0
for guess in (g for w in words for g in rules(w)):
    tries += 1
    if hashlib.sha256(guess.encode()).hexdigest() == target:
        print('found', guess, 'after', tries, 'tries')
        break
```

```output
found Summer2026 after 72 tries
```

Capital letter and year add almost nothing.

> [!watch] Holding cracked passwords carelessly
> Report which accounts are weak, not the passwords, and destroy the working files.

### Check yourself

<details class="answer">
<summary>What is a mangling rule?</summary>

A way of turning one word into many guesses.
</details>

<details class="answer">
<summary>What makes guessing slow for the attacker?</summary>

A memory-hard hash and a long random password.
</details>

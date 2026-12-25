---
id: SYM-05.06
title: "Encrypting disks and databases"
level: L5
hard: false
prereqs: [SYM-05.05]
cues: ["XTS", "disk encryption", "database encryption", "searchable encryption", "private contact lookup"]
---

A disk sector has no spare room for a tag or nonce. **XTS** encrypts each block with a tweak made from its position. It hides content and does not detect tampering. **Wide-block** designs make any change scramble the whole sector.

Encryption at **driver** level (the whole disk) protects a lost device and nothing while it runs. **File** or field level can keep some users out, and leaks names, sizes and patterns.

**Searching encrypted fields:** store a keyed MAC of the value as an index. Equal values stay visible. A **protected phone book** hashes the name to find the entry and derives the key for that entry from the name, so you can look up a person you know but not list everyone.

#### Example

```python
import hashlib
def slow(tag, name):
    return hashlib.pbkdf2_hmac('sha256', name.encode(), tag, 20000, 32)

book = {}
def add(name, number):
    book[slow(b'index', name)] = bytes(a ^ b for a, b in zip(number.encode(), slow(b'key', name)))

def look(name):
    c = book.get(slow(b'index', name))
    return bytes(a ^ b for a, b in zip(c, slow(b'key', name))).decode() if c else 'none'

add('Ann Lee', '555-0101')
print(look('Ann Lee'), look('Bob Roe'))
```

```output
555-0101 none
```

Common names can still be guessed one by one; the slow function only raises the price.

> [!watch] Thinking full-disk encryption protects a running, unlocked machine
> The system decrypts for whoever is logged in.

### Check yourself

<details class="answer">
<summary>Does XTS detect changes?</summary>

No.
</details>

<details class="answer">
<summary>What does a keyed index leak?</summary>

Which records share a value.
</details>

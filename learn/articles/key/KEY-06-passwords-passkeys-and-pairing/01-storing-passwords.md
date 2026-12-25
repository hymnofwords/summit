---
id: KEY-06.01
title: "Storing passwords"
level: L3
hard: false
prereqs: []
cues: ["salt", "pepper", "bcrypt", "scrypt", "Argon2id", "dictionary attack", "rehash on login"]
---

A stolen table of plain hashes falls to **dictionary attacks**, and equal passwords show as equal hashes. A random **salt** per user forces separate work. A **slow** function raises the price of each guess, and a **memory-hard** one (scrypt, Argon2id) makes graphics cards and custom chips less useful. A **pepper** is a secret key kept outside the database.

Old Unix `crypt(3)` already had a salt and repetition, sized for 1970s machines. Upgrade old hashes when the user next logs in.

#### Example: crack fast hashes, then price slow ones

```python
import hashlib, os
words = ['123456', 'password', 'dragon', 'summit', 'letmein']
leaked = hashlib.sha256(b'summit').hexdigest()
print(next(w for w in words if hashlib.sha256(w.encode()).hexdigest() == leaked))

salt = os.urandom(16)
stored = hashlib.scrypt(b'summit', salt=salt, n=2**14, r=8, p=1)
def login(pw):
    return hashlib.scrypt(pw.encode(), salt=salt, n=2**14, r=8, p=1) == stored

print(login('summit'), login('Summit'))
print(128 * 8 * 2**14 // 2**20, 'MB of memory per guess')
```

```output
summit
True False
16 MB of memory per guess
```

A card that tries billions of SHA-256 guesses a second manages only a tiny fraction of that with 16 MB each.

> [!watch] A single fast hash
> Use a password function.

> [!watch] Composition rules and forced monthly changes
> NIST's 2025 guidance drops them; check against leaked lists instead.

### Check yourself

<details class="answer">
<summary>What does a salt prevent?</summary>

One computation serving many users.
</details>

<details class="answer">
<summary>Where is a pepper kept?</summary>

Outside the password database.
</details>

---
id: SEC-11.02
title: "Secure coding and review"
level: L3
hard: false
prereqs: [SEC-11.01]
cues: ["secure coding practices", "input validation", "code review", "error handling", "static analysis"]
---

Validate input against what is **allowed**. Fail **closed**: on error, refuse. Do not leak details in messages. Use standard libraries for cryptography. Keep secrets out of source. In review, follow data from entry to use, and read what happens on the failure path. Static analysis finds known patterns; people find wrong intent.

#### Example: fail open against fail closed

```python
def check_service(user):
    raise TimeoutError

def open_fail(user):
    try:
        return check_service(user)
    except Exception:
        return True

def closed_fail(user):
    try:
        return check_service(user)
    except Exception:
        return False

print(open_fail('eve'), closed_fail('eve'))
```

```output
True False
```

> [!watch] Catching every error and carrying on
> The check silently stops checking.

### Check yourself

<details class="answer">
<summary>What should happen if the permission service is down?</summary>

Refuse.
</details>

<details class="answer">
<summary>Allow list or block list?</summary>

Allow list.
</details>

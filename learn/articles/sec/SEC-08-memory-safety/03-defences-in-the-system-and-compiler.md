---
id: SEC-08.03
title: "Defences in the system and compiler"
level: L4
hard: false
prereqs: []
cues: ["stack canary", "ASLR", "DEP", "NX", "control flow integrity", "hardening flags"]
---

- **Canary:** a random value before the return address, checked on return.
- **No-execute (DEP):** data memory cannot run as code.
- **ASLR:** addresses change each run.
- **Control-flow integrity** and hardware pointer checks: jumps must go to sensible places.

They raise the cost; attackers reuse existing code or leak addresses first. Keep them **all** on.

#### Example: a canary

```python
import secrets
canary = secrets.token_bytes(4)
def run(data):
    frame = bytearray(8) + bytearray(canary) + bytearray(4)
    frame[0:len(data)] = data
    return 'returns normally' if frame[8:12] == canary else 'aborts: stack smashed'

print(run(b'AAAA'))
print(run(b'A' * 16))
```

```output
returns normally
aborts: stack smashed
```

> [!watch] Believing a canary fixes the bug
> The program still crashes, and other data may be hit.

### Check yourself

<details class="answer">
<summary>What does ASLR hide?</summary>

Where code and data are.
</details>

<details class="answer">
<summary>What does no-execute block?</summary>

Running injected data as instructions.
</details>

---
id: SEC-16.02
title: "Detect, contain, remove, recover"
level: L4
hard: false
prereqs: [SEC-16.01]
cues: ["detection", "containment", "eradication", "recovery", "notification", "chain of events"]
---

**Confirm** and record the time. **Contain**: isolate machines (prefer network isolation to power off, which loses memory), disable accounts, block addresses. Watch for the intruder's other routes. **Eradicate**: patch the entry, remove persistence, reset credentials. **Recover** from known-good backups, in order of need, with extra monitoring. Meet legal notification deadlines. Use a separate channel if mail may be compromised.

#### Example: build the timeline

```python
events = [('10:42', 'files encrypted'), ('09:05', 'mail with attachment opened'), ('09:20', 'new admin account'), ('10:45', 'alert raised')]
for t, what in sorted(events):
    print(t, what)
```

```output
09:05 mail with attachment opened
09:20 new admin account
10:42 files encrypted
10:45 alert raised
```

The alert came 100 minutes after the first step: that gap is the thing to shrink.

> [!watch] Fixing one machine while others are still held
> Scope first, then act together.

### Check yourself

<details class="answer">
<summary>Why not switch off at once?</summary>

Evidence in memory disappears.
</details>

<details class="answer">
<summary>What must precede recovery?</summary>

Closing the way in.
</details>

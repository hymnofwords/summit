---
id: SEC-09.05
title: "Logs, SIEM and monitoring"
level: L4
hard: false
prereqs: [SEC-09.04]
cues: ["log analysis", "SIEM", "correlation", "retention", "network monitoring", "APT"]
---

Record logins, failures, rights changes, new programs and outbound connections. Send logs **away** from the machine that made them, keep clocks in step, keep them long enough, leave passwords and tokens out. A **SIEM** collects and **correlates** them. Patient intruders (**advanced persistent threats**) stay quiet for months, using ordinary tools, so look for unusual sequences and hunt on purpose.

#### Example: many failures, then success

```python
log = [('09:00', 'eve', 'fail')] * 6 + [('09:02', 'eve', 'ok'), ('09:05', 'ann', 'fail'), ('09:06', 'ann', 'ok')]
fails = {}
for t, user, result in log:
    if result == 'fail':
        fails[user] = fails.get(user, 0) + 1
    else:
        if fails.get(user, 0) >= 5:
            print(t, 'alert: success after', fails[user], 'failures for', user)
        fails[user] = 0
```

```output
09:02 alert: success after 6 failures for eve
```

> [!watch] Logs on the same host only
> An intruder erases them.

### Check yourself

<details class="answer">
<summary>Why synchronise clocks?</summary>

To order events from different machines.
</details>

<details class="answer">
<summary>What should never be logged?</summary>

Passwords, keys and tokens.
</details>

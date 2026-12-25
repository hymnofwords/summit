---
id: SEC-17.03
title: "Networks and phones"
level: L4
hard: false
prereqs: [SEC-17.02]
cues: ["network forensics", "flow records", "packet capture", "mobile forensics", "NIST 800-101"]
---

**Network** evidence: flow records (who, when, how much), DNS and proxy logs, captures if running. You usually cannot collect yesterday's packets later. **Phones** are encrypted and can be wiped remotely: isolate from radio (a shielded bag or flight mode), keep powered, use lawful specialist tools (see NIST SP 800-101). Cloud data needs the provider and legal process.

#### Example: find a large upload

```python
flows = [('10.0.0.4', 'backup.example', 900), ('10.0.0.9', 'unknown.test', 48000), ('10.0.0.4', 'mail.example', 30)]
known = {'backup.example', 'mail.example'}
for src, dst, mb in flows:
    if dst not in known and mb > 1000:
        print(src, 'sent', mb, 'MB to', dst)
```

```output
10.0.0.9 sent 48000 MB to unknown.test
```

> [!watch] Leaving a seized phone connected
> It may be wiped.

### Check yourself

<details class="answer">
<summary>What do flow records omit?</summary>

The content.
</details>

<details class="answer">
<summary>Why block a phone's radio?</summary>

To stop remote changes.
</details>

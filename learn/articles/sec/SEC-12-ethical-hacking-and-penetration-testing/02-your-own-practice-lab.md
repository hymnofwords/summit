---
id: SEC-12.02
title: "Your own practice lab"
level: L2
hard: false
prereqs: []
cues: ["home lab", "virtual machine", "host only network", "snapshot", "vulnerable machine"]
---

Use **virtual machines** on a network that cannot reach others (host-only). One attacker machine (Kali is common), one or two deliberately weak targets (Juice Shop, DVWA, Metasploitable). Take **snapshots** to reset. Keep real data out, never expose targets to the internet, update the host. Legal online ranges and capture-the-flag events also work.

#### Example: a lab checklist

```python
lab = {'network': 'host-only', 'snapshot_taken': True, 'target_has_real_data': False, 'target_reachable_from_internet': False}
ready = (lab['network'] == 'host-only' and lab['snapshot_taken']
         and not lab['target_has_real_data'] and not lab['target_reachable_from_internet'])
print('ready' if ready else 'fix the lab first')
```

```output
ready
```

> [!watch] A weak machine on your home network
> Anything on that network can use it.

### Check yourself

<details class="answer">
<summary>Why host-only networking?</summary>

The weak targets cannot be reached from outside.
</details>

<details class="answer">
<summary>What does a snapshot give you?</summary>

A quick return to a clean state.
</details>

---
id: SEC-09.06
title: "Endpoints, patching and hardening"
level: L3
hard: false
prereqs: []
cues: ["endpoint security", "EDR", "patch management", "hardening", "DDoS", "backups"]
---

**Harden:** remove unused software and services, change default passwords, limit rights, encrypt disks, lock screens. **Patch** quickly, first what is exposed and already exploited. **Endpoint detection and response** watches behaviour on the machine. **Backups:** several copies, one offline or unchangeable, restore **tested**. For **denial of service** floods, use upstream providers, rate limits and spare capacity: your own link can be filled before your firewall acts.

#### Example: what to patch first

```python
found = [('web server', 9.8, True, True), ('test box', 9.8, False, False), ('mail gateway', 7.5, True, True), ('printer', 5.0, False, False)]
for name, score, exposed, exploited in sorted(found, key=lambda f: (f[3], f[2], f[1]), reverse=True):
    print(name, score, 'exposed' if exposed else 'internal', 'exploited' if exploited else '')
```

```output
web server 9.8 exposed exploited
mail gateway 7.5 exposed exploited
test box 9.8 internal 
printer 5.0 internal
```

The 7.5 under attack on the edge comes before the 9.8 on a closed test box.

> [!watch] A backup never restored
> It is a hope, not a backup.

### Check yourself

<details class="answer">
<summary>What makes a backup survive ransomware?</summary>

A copy the attacker cannot alter or reach.
</details>

<details class="answer">
<summary>What order should patches follow?</summary>

Actively exploited and exposed first.
</details>

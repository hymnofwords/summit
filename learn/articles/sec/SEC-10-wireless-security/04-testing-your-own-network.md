---
id: SEC-10.04
title: "Testing your own network"
level: L3
hard: false
prereqs: []
cues: ["wireless audit", "evil twin", "rogue access point", "WPS", "lab"]
---

An audit of **your own** network asks: which protection, is WPS on, is the passphrase in a known list, are there access points you did not install, do guests reach your machines? An **evil twin** is a false access point copying a name; users who accept certificate warnings or type the Wi-Fi password into a web page lose it. Practise on a spare router that carries nothing real. Jamming and forging frames against other people's networks is illegal.

#### Example: find strangers using your name

```python
mine = {'aa:11', 'aa:12'}
heard = [('HomeNet', 'aa:11', 'WPA3'), ('HomeNet', 'aa:12', 'WPA3'), ('HomeNet', 'ff:09', 'open'), ('Cafe', 'cc:01', 'WPA2')]
for name, addr, security in heard:
    if name == 'HomeNet' and addr not in mine:
        print('suspicious:', addr, security)
```

```output
suspicious: ff:09 open
```

> [!watch] Joining whatever matches the name
> Check that protection and warnings have not changed.

### Check yourself

<details class="answer">
<summary>What is an evil twin?</summary>

A fake access point imitating a real one.
</details>

<details class="answer">
<summary>Where should you practise?</summary>

On your own isolated equipment.
</details>

---
id: KEY-08.04
title: "Banks, telephones and mainframes"
level: L4
hard: false
prereqs: [KEY-08.03]
cues: ["IBM key management", "Common Cryptographic Architecture", "PIN keys", "ISDN", "STU-III"]
---

**IBM's hierarchy:** a **master key** held in hardware protects **key-encrypting keys**, which protect **data keys**. Each key carries a tag saying what it may do (the **control vector** of the Common Cryptographic Architecture), and the hardware enforces it, so a PIN key cannot be used to decrypt data.

The same period produced **MITRENET** and secure **ISDN** designs for networks, and the US government's **STU-III** secure telephone, with a removable key in the user's hand.

#### Example: a hierarchy with enforced uses

```python
keys = {'master': ('wrap', None), 'kek': ('wrap', 'master'), 'pin': ('pin-check', 'kek'), 'data': ('encrypt', 'kek')}
def use(name, action):
    return 'ok' if keys[name][0] == action else 'refused by hardware'

for name, (purpose, parent) in keys.items():
    print(f'{name:6} {purpose:9} protected by {parent}')
print(use('pin', 'encrypt'))
```

```output
master wrap      protected by None
kek    wrap      protected by master
pin    pin-check protected by kek
data   encrypt   protected by kek
refused by hardware
```

One key at the top needs physical protection; the rest can be stored wrapped.

> [!watch] Letting one key do every job
> Then any interface that uses it can be turned against the others.

### Check yourself

<details class="answer">
<summary>What sits at the top of the hierarchy?</summary>

The master key in hardware.
</details>

<details class="answer">
<summary>What does a control vector do?</summary>

Restricts what a key can be used for.
</details>

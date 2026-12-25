---
id: SEC-10.03
title: "WPA, WPA2, WPA3 and weak passwords"
level: L5
hard: false
prereqs: [SEC-10.02]
cues: ["TKIP", "CCMP", "four way handshake", "offline dictionary attack", "SAE", "PMF", "KRACK"]
---

**WPA** used TKIP as a stopgap on old hardware. **WPA2** uses AES (CCMP) and a **four-way handshake** to make session keys from the master key and two fresh numbers. In personal mode the master key comes from the passphrase and SSID, so whoever records a handshake can **test guesses offline**. A forged **deauthentication** frame can push a client to reconnect and produce one. **WPA3** uses SAE, a password-authenticated exchange ([[KEY-06.04]]) allowing one guess per attempt, and requires **protected management frames**. The 2017 KRACK flaw was fixed by updates. **Enterprise** mode gives each user their own credentials.

#### Example: what passphrase length buys

```python
rate = 1_000_000
for name, size in [('common word list', 10**7), ('8 lowercase', 26**8), ('12 random', 62**12), ('5 random words', 7776**5)]:
    print(f'{name:17} {size / rate / 86400:.3g} days')
```

```output
common word list  0.000116 days
8 lowercase       2.42 days
12 random         3.73e+10 days
5 random words    3.29e+08 days
```

(Guess rate assumed: a million a second.) Random and long wins.

> [!watch] A phone number or family name as passphrase
> It is in every guess list.

### Check yourself

<details class="answer">
<summary>What does WPA3 change about guessing?</summary>

A recording no longer allows offline testing.
</details>

<details class="answer">
<summary>Why does the SSID matter in WPA2?</summary>

It salts the derivation; common names help precomputed tables.
</details>

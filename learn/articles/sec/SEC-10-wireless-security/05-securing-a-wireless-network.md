---
id: SEC-10.05
title: "Securing a wireless network"
level: L2
hard: false
prereqs: []
cues: ["router hardening", "guest network", "WPS", "firmware update", "public Wi-Fi"]
---

1. WPA3, or WPA2 with AES.
2. A passphrase of several random words.
3. Change the router's admin password; no administration from the internet.
4. Turn off WPS and UPnP unless needed.
5. Update firmware; replace unsupported devices.
6. Separate guest and gadget networks.

On public Wi-Fi rely on HTTPS or a VPN and heed warnings.

#### Example: check a settings sheet

```python
router = {'mode': 'WPA2-AES', 'passphrase_len': 9, 'wps': True, 'admin_default': False, 'guest': False}
problems = [msg for bad, msg in [(router['passphrase_len'] < 14, 'longer passphrase'), (router['wps'], 'turn WPS off'),
            (router['admin_default'], 'change admin password'), (not router['guest'], 'add guest network')] if bad]
print(problems)
```

```output
['longer passphrase', 'turn WPS off', 'add guest network']
```

> [!watch] A router that no longer gets updates
> Known holes stay open.

### Check yourself

<details class="answer">
<summary>Why switch off WPS?</summary>

Its PIN can be guessed.
</details>

<details class="answer">
<summary>Is the router password the Wi-Fi passphrase?</summary>

No, set both and make them different.
</details>

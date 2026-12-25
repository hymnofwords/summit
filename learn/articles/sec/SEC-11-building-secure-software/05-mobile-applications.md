---
id: SEC-11.05
title: "Mobile applications"
level: L3
hard: false
prereqs: []
cues: ["mobile security", "app sandbox", "permissions", "secure storage", "certificate pinning", "device management"]
---

Phones **sandbox** apps and ask for permissions. Ask for few. Store secrets in the system keystore, use TLS, keep service keys on the server since any app can be taken apart, and validate on the server. Lost devices need screen lock, encryption and remote wipe; organisations use device management (see NIST SP 800-124).

#### Example: review a permission list

```python
needs = {'torch': {'camera'}, 'maps': {'location', 'network'}}
asks = {'torch': {'camera', 'contacts', 'location'}, 'maps': {'location', 'network'}}
for app in asks:
    print(app, sorted(asks[app] - needs[app]))
```

```output
torch ['contacts', 'location']
maps []
```

> [!watch] Hiding an API key inside the app
> It can be extracted.

### Check yourself

<details class="answer">
<summary>Where should a secret token be kept?</summary>

In the platform's secure storage.
</details>

<details class="answer">
<summary>Can the server trust the app's checks?</summary>

No.
</details>

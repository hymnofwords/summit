---
id: KEY-04.01
title: "From SSL to TLS"
level: L3
hard: false
prereqs: []
cues: ["SSL history", "TLS versions", "using TLS in code", "certificate verification off"]
---

Netscape made **SSL** in the 1990s. SSL 2 and 3 are broken and banned. TLS 1.0 and 1.1 are retired. **1.2** is still common and safe when configured well; **1.3** (2018) removed old choices and shortened the handshake.

Using it well is mostly not interfering: default settings check the certificate chain **and** the host name. The dangerous line in real code is the one that turns this off to silence an error.

#### Example: safe defaults against unsafe ones

```python
import ssl
good = ssl.create_default_context()
print(good.check_hostname, good.verify_mode == ssl.CERT_REQUIRED)

bad = ssl.create_default_context()
bad.check_hostname = False
bad.verify_mode = ssl.CERT_NONE
print(bad.check_hostname, bad.verify_mode == ssl.CERT_REQUIRED)
```

```output
True True
False False
```

The second context encrypts to **whoever answers**, including an attacker in the middle.

> [!watch] verify=False to make it work
> Fix the certificate or the trust store.

### Check yourself

<details class="answer">
<summary>Which versions should a new system allow?</summary>

1.3, with 1.2 if needed.
</details>

<details class="answer">
<summary>Why check the host name?</summary>

A valid certificate for another site proves nothing about this one.
</details>

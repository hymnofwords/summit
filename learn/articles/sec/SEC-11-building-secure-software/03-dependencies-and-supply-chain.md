---
id: SEC-11.03
title: "Dependencies and supply chain"
level: L4
hard: false
prereqs: [SEC-11.02]
cues: ["third party libraries", "SBOM", "lock file", "typosquatting", "CVE", "Log4Shell", "xz backdoor"]
---

Most of an application is other people's code. Risks: known flaws (**Log4Shell**, 2021), packages with look-alike names, a maintainer account taken over, a planted backdoor (**xz**, 2024), a compromised build server (**SolarWinds**, 2020). Keep a list (**SBOM**), pin versions with hashes, update on purpose, use few dependencies, protect the pipeline and sign releases.

#### Example: pin by hash

```python
import hashlib
good = b'library version 1.4.2'
locked = hashlib.sha256(good).hexdigest()
def install(blob):
    return 'installed' if hashlib.sha256(blob).hexdigest() == locked else 'refused: hash differs'

print(install(good))
print(install(b'library version 1.4.2 with extra'))
```

```output
installed
refused: hash differs
```

> [!watch] Pinning and never updating
> Old pinned code keeps its old holes.

### Check yourself

<details class="answer">
<summary>What is an SBOM?</summary>

A list of the components in your software.
</details>

<details class="answer">
<summary>Does a hash prove a library is safe?</summary>

Only that it is the one you chose.
</details>

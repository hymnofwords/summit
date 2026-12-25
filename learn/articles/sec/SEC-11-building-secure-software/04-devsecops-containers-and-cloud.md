---
id: SEC-11.04
title: "DevSecOps, containers and cloud"
level: L4
hard: false
prereqs: [SEC-11.03]
cues: ["DevSecOps", "Docker", "Kubernetes", "microservices", "cloud misconfiguration", "secrets", "shared responsibility"]
---

**DevSecOps** puts security checks in the delivery pipeline. **Containers** share the host's kernel: use small images, a non-root user, no secrets in layers, rebuild to patch. **Kubernetes**: restrict API access, set network policies, limit service accounts. **Microservices** must authenticate each other. In the **cloud**, the provider secures the platform and **you** secure your configuration, identities and data; public storage and over-broad roles are classic leaks.

#### Example: a pipeline gate

```python
import re
files = {'app.py': 'db = connect(os.environ["DB_PASS"])', 'deploy.yml': 'password: "hunter2-prod"', 'readme.md': 'set DB_PASS first'}
pattern = re.compile(r'(password|secret|token)\s*[:=]\s*["\'][^"\']+["\']', re.I)
print([name for name, text in files.items() if pattern.search(text)])
```

```output
['deploy.yml']
```

A secret that reached version control must be **changed**, not only deleted.

> [!watch] Trusting defaults
> Check who can reach each resource.

### Check yourself

<details class="answer">
<summary>Who secures your storage permissions in the cloud?</summary>

You.
</details>

<details class="answer">
<summary>Why not run a container as root?</summary>

A break-out then starts with more power.
</details>

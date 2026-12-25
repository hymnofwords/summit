---
id: SEC-13.04
title: "Choosing defensive tools"
level: L3
hard: false
prereqs: []
cues: ["open source security tools", "osquery", "Suricata", "Zeek", "Wazuh", "OpenVAS"]
---

Open tools cover much: **Wireshark** (packets), **Zeek** (network records), **Suricata** (IDS), **osquery** (ask machines questions), **Wazuh** (host monitoring), **OpenVAS** (vulnerability scanning). Choose by the question you need answered, who will maintain it and what it collects. A tool nobody watches adds risk.

#### Example: what coverage is missing?

```python
need = {'see packets', 'alert on attacks', 'inventory hosts', 'find known holes'}
have = {'Wireshark': {'see packets'}, 'Suricata': {'alert on attacks'}, 'OpenVAS': {'find known holes'}}
print(need - set().union(*have.values()))
```

```output
{'inventory hosts'}
```

> [!watch] Buying before knowing what you have
> Start with an inventory.

### Check yourself

<details class="answer">
<summary>Which tool asks hosts questions like a database?</summary>

osquery.
</details>

<details class="answer">
<summary>What does a security tool need besides installation?</summary>

Someone to read and maintain it.
</details>

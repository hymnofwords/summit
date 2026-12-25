---
id: SEC-02.03
title: "Frameworks: NIST CSF, ISO 27000 and critical controls"
level: L3
hard: false
prereqs: [SEC-02.02]
cues: ["NIST cybersecurity framework", "ISO 27001", "ISO 27002", "CIS controls", "NIST 800-53", "FedRAMP", "PCI DSS"]
---

| framework | what it is |
|---|---|
| NIST CSF 2.0 | six functions: **Govern, Identify, Protect, Detect, Respond, Recover** |
| ISO/IEC 27001 | a certifiable management system for security |
| ISO/IEC 27002 | guidance on the controls behind it |
| CIS Controls | 18 practical controls, in order of value |
| NIST SP 800-53 | a large catalogue, used by US federal systems (with FedRAMP for cloud) |
| PCI DSS | rules for anyone handling payment cards |

Start small: an inventory of devices and software, backups, patching, several-factor login, limited rights.

#### Example: sort actions into CSF functions

A written list of who owns each risk is **Govern**. An inventory is **Identify**. Several-factor login is **Protect**. Log alerts are **Detect**. Isolating a laptop is **Respond**. Restoring from backup is **Recover**.

> [!watch] Certificate on the wall, holes in the network
> Passing an audit shows a process exists, not that you cannot be broken into.

### Check yourself

<details class="answer">
<summary>Which function did version 2.0 of the CSF add?</summary>

Govern.
</details>

<details class="answer">
<summary>Which of these can an organisation be certified against?</summary>

ISO/IEC 27001.
</details>

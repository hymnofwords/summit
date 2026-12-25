---
id: SEC-02.01
title: "Assets, threats and risk"
level: L2
hard: false
prereqs: []
cues: ["what is a risk", "CIA triad", "threat actor", "attack chain", "threat landscape"]
---

An **asset** is data, a service, money or reputation. A **threat** is a criminal, an insider, a mistake, a flood. A **vulnerability** is what lets the threat succeed. Harm falls on **confidentiality** (seen by the wrong person), **integrity** (changed) or **availability** (not there when needed).

Attackers differ: criminals after money, states after information, activists after attention, insiders with access already. A break-in usually runs in stages (the **attack chain**: look, prepare, deliver, exploit, install, control, act). Breaking any stage can stop it.

#### Example: a small bakery

| asset | threat | weakness | harm |
|---|---|---|---|
| order system | ransomware | no tested backup | availability |
| customer list | stolen password | no second factor | confidentiality |
| price file | careless edit | anyone can change it | integrity |

> [!watch] Listing threats with no asset
> "Hackers exist" helps nobody decide anything.

### Check yourself

<details class="answer">
<summary>Deleted records harm which property most?</summary>

Availability, and integrity if the loss goes unnoticed.
</details>

<details class="answer">
<summary>Is an unpatched server a threat or a vulnerability?</summary>

A vulnerability.
</details>

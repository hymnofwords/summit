---
id: SEC-11.01
title: "Security through the development cycle"
level: L3
hard: false
prereqs: []
cues: ["secure SDLC", "requirements", "threat modelling", "abuse cases"]
---

**Requirements:** state what must be protected. **Design:** draw data flows and trust boundaries ([[SEC-01]]), pick standard components. **Build:** review and test. **Release:** scan, sign, document. **Operate:** log, patch, accept reports. A short check at each stage beats one long test before launch.

#### Example: an abuse case

Story: "A customer can reset a password by email." Abuse case: "A stranger requests resets to find which emails exist, or floods someone's inbox." Requirements that follow: same reply whether or not the account exists, rate limit, single-use link that expires.

> [!watch] A security review the day before release
> Design flaws cannot be fixed by then.

### Check yourself

<details class="answer">
<summary>Why the same reply for unknown emails?</summary>

So accounts cannot be discovered.
</details>

<details class="answer">
<summary>Which stage finds design flaws cheapest?</summary>

Design.
</details>

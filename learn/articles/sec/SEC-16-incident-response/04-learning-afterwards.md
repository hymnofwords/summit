---
id: SEC-16.04
title: "Learning afterwards"
level: L3
hard: false
prereqs: []
cues: ["post incident review", "blameless", "root cause", "metrics", "lessons learned"]
---

Within days, write what happened, when it was noticed, what helped, what slowed things. Keep it **blameless**: ask why the system allowed it. Turn findings into tasks with owners and dates, add a detection, update the playbook. Track time to detect and time to contain.

#### Example: ask why until it is fixable

Files encrypted, because an admin account was used, because its password was reused, because no password manager or second factor was required. Actions: require both for admin accounts.

> [!watch] "Cause: human error"
> It ends the inquiry before anything improves.

### Check yourself

<details class="answer">
<summary>What makes a review useful?</summary>

Actions with owners that get done.
</details>

<details class="answer">
<summary>Why blameless?</summary>

People then report honestly.
</details>

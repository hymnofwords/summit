---
id: SEC-05.01
title: "Proving identity and using several factors"
level: L2
hard: false
prereqs: []
cues: ["MFA", "two factor", "biometrics", "OTP", "push fatigue", "authentication protocols"]
---

Factors: something you **know** (password), **have** (phone, security key), **are** (fingerprint). Two of the same kind are not two factors. Strength differs: SMS codes can be redirected, app codes can be phished, push prompts can be approved out of fatigue, **security keys and passkeys** resist phishing. Biometrics usually unlock a key on your device; they cannot be changed if copied. NIST SP 800-63 grades this in **assurance levels**.

On networks, protocols such as Kerberos ([[KEY-08]]), RADIUS and EAP carry the proof.

#### Example: rank the options

| method | stolen password alone fails | fake page fails |
|---|---|---|
| SMS code | yes | no |
| app code | yes | no |
| push with number matching | yes | mostly not |
| passkey | yes | yes |

> [!watch] A weak recovery path
> If "lost my phone" is answered with an email link, that link is the real security.

### Check yourself

<details class="answer">
<summary>Password plus a secret question: how many factors?</summary>

One, both are things you know.
</details>

<details class="answer">
<summary>Which resists a fake login page?</summary>

A passkey or security key.
</details>

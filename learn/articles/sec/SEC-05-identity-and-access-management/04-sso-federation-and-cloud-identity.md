---
id: SEC-05.04
title: "Single sign-on, federation and cloud identity"
level: L4
hard: false
prereqs: [SEC-05.03]
cues: ["SSO", "SAML", "OpenID Connect", "OAuth", "identity as a service", "federation"]
---

**Single sign-on:** log in once to an identity provider and reach many apps. **Federation:** one organisation trusts another's sign-ins. **SAML** carries signed XML assertions; **OpenID Connect** carries signed tokens about who you are; **OAuth** delegates limited **access** ("this app may read my calendar"). **Identity as a service** runs the provider in the cloud.

One account now opens everything, so it needs the strongest login and monitoring.

#### Example: OAuth code flow with PKCE, in words

1. The app makes a random secret and sends its hash with you to the provider.
2. You log in there and approve a narrow **scope**.
3. The app gets a short code back.
4. It swaps the code, plus the original secret, for a token. A stolen code alone is useless.

> [!watch] Using an access token as proof of identity
> Use OpenID Connect's ID token for that.

### Check yourself

<details class="answer">
<summary>Which is for delegated access?</summary>

OAuth.
</details>

<details class="answer">
<summary>Why check the scope?</summary>

So an app gets no more than it needs.
</details>

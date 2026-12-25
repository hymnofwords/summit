---
id: KEY-06.02
title: "One login for many sites"
level: L3
hard: false
prereqs: [KEY-06.01]
cues: ["single sign on", "OpenID Connect", "OAuth", "password manager", "breach check"]
---

Passwords are cheap and universal, and people reuse them. **Single sign-on** lets one provider vouch for you: with **OpenID Connect**, the site sends you to the provider, gets back a code, and exchanges it for a signed **ID token**. A **password manager** gives each site a unique random password. Services compare new passwords against leaked lists without sending the password.

Checks that matter on the redirect path: the `state` value matches, the token's signature, issuer, audience and expiry are right, and the redirect address is exactly the registered one.

#### Example: verify a token's claims

```python
import hmac, hashlib, json
key = b'provider key'
def token(claims):
    body = json.dumps(claims, sort_keys=True).encode()
    return body, hmac.new(key, body, hashlib.sha256).hexdigest()

def accept(t, now):
    body, sig = t
    c = json.loads(body)
    return hmac.compare_digest(sig, token(c)[1]) and c['aud'] == 'shop' and c['exp'] > now

print(accept(token({'sub': 'ann', 'aud': 'shop', 'exp': 2000}), 1000))
print(accept(token({'sub': 'ann', 'aud': 'other-site', 'exp': 2000}), 1000))
```

```output
True
False
```

Real providers use public-key signatures; a shared key keeps the demo short.

> [!watch] Accepting a token meant for another site
> Check the audience.

### Check yourself

<details class="answer">
<summary>What is the state value for?</summary>

Tying the reply to the request you started.
</details>

<details class="answer">
<summary>Why unique passwords per site?</summary>

One leak then stays in one place.
</details>

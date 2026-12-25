---
id: SEC-18.02
title: "Tor, I2P, Freenet and Tails"
level: L4
hard: false
prereqs: [SEC-18.01]
cues: ["onion routing", "onion service", "I2P", "Freenet", "Hyphanet", "Tails", "censorship circumvention", "bridges"]
---

**Tor** wraps data in three layers of encryption, one per relay. The **exit** sees unencrypted content if the site lacks HTTPS. **Onion services** keep the server's location hidden too. **Bridges** help where Tor is blocked. **I2P** and **Freenet** (now Hyphanet) are networks for services and storage inside themselves. **Tails** is a live system that uses Tor and forgets on shutdown. An observer of **both ends** can match timing.

#### Example: peeling layers

```python
message = 'GET news'
for relay in ['exit', 'middle', 'entry']:
    message = {'for': relay, 'inside': message}
for relay in ['entry', 'middle', 'exit']:
    assert message['for'] == relay
    message = message['inside']
    print(relay, 'passes on', 'the request' if isinstance(message, str) else 'a sealed layer')
```

```output
entry passes on a sealed layer
middle passes on a sealed layer
exit passes on the request
```

Nesting stands in for encryption here.

> [!watch] Logging in to your real account over Tor
> The site now knows who you are.

### Check yourself

<details class="answer">
<summary>Which relay knows your address?</summary>

The entry.
</details>

<details class="answer">
<summary>What still needs HTTPS?</summary>

The hop from exit to site.
</details>

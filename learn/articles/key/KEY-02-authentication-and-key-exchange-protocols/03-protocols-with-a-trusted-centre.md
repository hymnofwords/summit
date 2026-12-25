---
id: KEY-02.03
title: "Protocols with a trusted centre"
level: L5
hard: false
prereqs: [KEY-02.02]
cues: ["Wide Mouth Frog", "Yahalom", "Needham-Schroeder", "Otway-Rees", "Neuman-Stubblebine", "replay old session key"]
---

| protocol | idea | note |
|---|---|---|
| Wide-Mouth Frog | Alice picks the key, the centre forwards it with a timestamp | needs good clocks |
| Yahalom | Bob contacts the centre, both send nonces | nonces give freshness |
| Needham–Schroeder | nonces and a ticket for Bob | **Bob cannot tell the ticket is new** |
| Otway–Rees | a run identifier in every part | checks matter |
| Kerberos | tickets with lifetimes | [[KEY-08]] |
| Neuman–Stubblebine | tickets reused safely with fresh nonces | |

The Needham–Schroeder flaw (noted by Denning and Sacco): an attacker who once learned an old session key can replay its ticket and Bob accepts it. Timestamps or a nonce from Bob fix it.

#### Example: replay, then stop it

```python
now = 1000
def accept(ticket, check_time):
    key, issued = ticket
    return not check_time or now - issued <= 60

old_ticket = ('leaked-session-key', 100)
print(accept(old_ticket, False), accept(old_ticket, True))
```

```output
True False
```

The ticket itself must be authenticated, or the attacker would change the time.

> [!watch] Assuming an encrypted message is new
> Encryption says nothing about age.

### Check yourself

<details class="answer">
<summary>What did the original Needham–Schroeder lack?</summary>

Proof to Bob that the ticket was fresh.
</details>

<details class="answer">
<summary>What do timestamps depend on?</summary>

Reasonably synchronised clocks.
</details>

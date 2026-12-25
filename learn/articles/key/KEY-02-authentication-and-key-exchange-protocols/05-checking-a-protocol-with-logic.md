---
id: KEY-02.05
title: "Checking a protocol with logic"
level: L6
hard: false
prereqs: [KEY-02.04]
cues: ["BAN logic", "model checking", "Tamarin", "ProVerif", "Lowe attack"]
---

**Belief logic** (BAN, 1989) tracks what each party may conclude from each message. **State search** explores every move an attacker can make. **Provers** such as Tamarin and ProVerif do this for real standards.

A proof covers the model. It does not cover leaked keys the model forbids, coding errors or timing. The famous case: Needham–Schroeder's public-key protocol was believed correct for 17 years until Lowe found an attack in 1995 by machine search.

#### Example: the search finds the attack

Messages: $A \to B: \{N_a, A\}_B$; $B \to A: \{N_a, N_b\}_A$; $A \to B: \{N_b\}_B$. Alice starts a session with Mallory, who reuses her messages with Bob.

```python
def run(with_name):
    known = {'Na'}
    msg1_to_bob = ('Na', 'Alice')
    reply = ('Na', 'Nb', 'Bob') if with_name else ('Na', 'Nb')
    alice_expected_peer = 'Mallory'
    if with_name and reply[2] != alice_expected_peer:
        return 'Alice stops: the reply is from Bob'
    known.add(reply[1])
    return 'Mallory knows Nb: ' + str('Nb' in known)

print(run(False))
print(run(True))
```

```output
Mallory knows Nb: True
Alice stops: the reply is from Bob
```

This is the found attack replayed rather than a general search. The repair, adding Bob's name to the second message, is one field.

> [!watch] "It has been proven secure"
> Ask which model and which assumptions.

### Check yourself

<details class="answer">
<summary>What was the fix for the 1995 attack?</summary>

Name the responder in its reply.
</details>

<details class="answer">
<summary>Name one thing a proof may not cover.</summary>

Timing leaks.
</details>

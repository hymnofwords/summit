---
id: KEY-02.04
title: "Protocols with public keys"
level: L5
hard: false
prereqs: [KEY-02.03]
cues: ["Denning-Sacco", "Woo-Lam", "DASS", "missing identity attack", "protocol design rules"]
---

**Denning–Sacco:** Alice sends certificates plus the session key, signed with her key and encrypted to Bob. The signed part names nobody, so **Bob can re-encrypt it to Carol**, who believes she is talking to Alice. **Woo–Lam** and **DASS** are other designs from the same period, several with flaws found later.

Design rules that came out of this work: say in each message what it means; name the parties; do not assume freshness from encryption; sign before encrypting when the signer must see the content; state plainly what trust each party needs.

#### Example: the missing name

```python
def signed_by_alice(content):
    return ('alice-signature', content)

msg = signed_by_alice({'key': 'k123', 'time': 500})
def carol_accepts(m, me, need_name):
    who, content = m
    return who == 'alice-signature' and (not need_name or content.get('to') == me)

print(carol_accepts(msg, 'carol', False), carol_accepts(msg, 'carol', True))
```

```output
True False
```

Bob forwarded Alice's signed key. Without a recipient name, Carol cannot tell.

> [!watch] Signed but addressed to no one
> Anyone can be the addressee.

### Check yourself

<details class="answer">
<summary>Who can attack Denning–Sacco?</summary>

The legitimate receiver, Bob.
</details>

<details class="answer">
<summary>The fix?</summary>

Put the intended recipient inside the signature.
</details>

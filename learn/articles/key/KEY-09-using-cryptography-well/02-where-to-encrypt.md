---
id: KEY-09.02
title: "Where to encrypt"
level: L3
hard: false
prereqs: [KEY-09.01]
cues: ["link encryption", "end to end encryption", "layers"]
---

**Link by link:** each hop encrypts to the next. It can hide addresses on that link, and every node in between sees the data. **End to end:** sealed by the sender, opened by the receiver; addresses stay visible for routing. Using **both** hides more from outsiders while keeping content from the middle.

#### Example: who sees what

```python
hops = ['your router', 'provider', 'mail server', 'friend']
def readers(mode):
    if mode == 'link':
        return [h for h in hops]
    return ['friend']

print('link by link:', readers('link'))
print('end to end:', readers('end'))
```

```output
link by link: ['your router', 'provider', 'mail server', 'friend']
end to end: ['friend']
```

With link encryption every node that decrypts and re-encrypts can read the message.

> [!watch] "It is encrypted in transit and at rest"
> The server in the middle may still read it all.

### Check yourself

<details class="answer">
<summary>What can link encryption hide that end to end cannot?</summary>

Addresses, on that link.
</details>

<details class="answer">
<summary>What hides content from the server?</summary>

End-to-end encryption.
</details>

## The 60-second version

**Kerberos** lets you type a password once and reach many services. A trusted **key distribution centre** issues time-limited **tickets**. It uses symmetric cryptography only. Version 5 runs Microsoft's Active Directory networks. Its weak points are weak passwords, stolen tickets and a compromised centre.

![The user gets a ticket-granting ticket, then a service ticket, then talks to the service.](img/idea.svg)

## Use this when

You work with company logins, or read about ticket attacks.

**Not this topic:** the protocol ancestors are [[KEY-02.03]].

### Why the library needs its own ticket

You sign in once in the morning and later open two campus services. In Kerberos, why would the library and the print service each receive a different ticket?

Your initial sign-in gives you a way to request service tickets. A ticket for the library is intended for the library, while another is issued for printing. Like a campus office issuing room-specific passes, the ticket service lets you visit several places without handing each one your original password. Tickets also expire.

## When you're stuck on a problem like this

For each ticket ask: which key encrypts it, who can open it, how long is it good for, and what else proves the sender holds the session key.

<details class="answer">
<summary>Why might printing stop while a previously opened library session still works?</summary>

Tickets and application sessions have their own lifetimes. Obtaining a fresh ticket for printing can fail while a library session established earlier remains open. Draw the start and expiry times separately for each service.
</details>

## Cheat card

| item | meaning |
|---|---|
| TGT | ticket to get tickets |
| service ticket | for one service |
| authenticator | proof of the session key, now |
| pre-authentication | prove the password first |

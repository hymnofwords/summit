## The 60-second version

**TLS** gives a connection that is private, tamper-evident and, normally, authenticated at the server's end. In TLS 1.3 both sides send Diffie–Hellman shares in the first messages, the server signs the conversation with its certificate key, and records are sealed with an AEAD. Use the library's defaults and never switch off certificate checks.

![Hello messages share keys, the server proves who it is, and protected data follows.](img/idea.svg)

## Use this when

Your program talks over a network, or you read a connection error.

**Not this topic:** how packets travel is in [[NET-01]].

### Why the handshake comes first

You open a secure connection to a bookshop. Before the first catalogue page arrives, your browser and the server exchange several messages. What does that preparation buy you?

In a typical certificate-based handshake the browser verifies the server's identity and the two sides establish traffic keys. They can then protect many records efficiently. Imagine ordering three pages over the same connection. The handshake cost can be shared across all three, while each record still receives its own protection.

## When you're stuck on a problem like this

Ask: which version, is the certificate checked, is the name checked, is early data used, and what does the protocol inside assume?

<details class="answer">
<summary>A shop sends the wrong book over a correctly protected connection. Did the connection fail?</summary>

The channel may have delivered exactly what the shop sent. Matching the delivered book to the order is an application responsibility. Compare the order record with the item selected before blaming the transport.
</details>

## Cheat card

| part | job |
|---|---|
| key shares | fresh shared secret |
| certificate and signature | who the server is |
| finished | nothing was altered |
| records | AEAD with counting nonces |

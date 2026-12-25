## The 60-second version

**End-to-end** encryption means only the people talking hold the keys; servers carry sealed messages. It does not hide who talks to whom, or protect a compromised phone. Signal sets up a chat with prekeys (X3DH) and then **ratchets** keys so that a leak neither exposes old messages nor lasts for ever.

![Only the two ends hold keys and the server passes sealed messages along.](img/idea.svg)

## Use this when

You choose a messenger or design private communication.

**Not this topic:** the connection to the server is [[KEY-04]].

### How far does the envelope travel?

Draw three boxes for your phone, a messaging service and a friend's phone. A protected connection joins each phone to the service. Can you tell from those lines alone whether the service can read the message?

Each connection ends at the service. To reason about end-to-end privacy, draw another envelope around the message and mark which devices can open it. Then include linked laptops and backup copies in the drawing. Following the keys often tells you more than counting padlocks on the route.

## When you're stuck on a problem like this

List who can read each message, who knows it was sent, and what happens after a phone is stolen.

<details class="answer">
<summary>A conversation is end-to-end encrypted. Can the recipient still make a screenshot?</summary>

The recipient's device must display the message to its user. Once displayed, the content can be copied by that person. The protection offered during delivery has a different boundary from what recipients do afterwards.
</details>

## Cheat card

| property | meaning |
|---|---|
| forward secrecy | old messages stay safe |
| post-compromise security | later messages become safe again |
| safety number | check for a swapped key |

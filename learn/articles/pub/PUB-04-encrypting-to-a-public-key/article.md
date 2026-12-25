## The 60-second version

Do not encrypt data with a public-key operation. Make a symmetric key with a **KEM** (key encapsulation), then encrypt the data with an AEAD. The standard recipe is **HPKE**.

![The public key produces a shared key and a capsule, and an AEAD uses the key on the data.](img/idea.svg)

## Use this when

You send something to a person or server that is not online with you.

**Not this topic:** proving who sent it needs [[PUB-05]].

### Sending one video to three people

You want three classmates to watch the same private video. Must you encrypt a large video separately for each classmate?

A hybrid design encrypts the video once with a fresh content key. It then protects that small key separately for each intended recipient using their public key. Each classmate opens their own copy of the key and uses it on the shared video. Most of the storage belongs to the video, so the extra recipients add comparatively little.

## When you're stuck on a problem like this

List every field of the message and say who can change it and what notices. Include the version number and the choice of algorithm in what is protected. Decide what the receiver does when a check fails.

<details class="answer">
<summary>A fourth classmate joins the video group. Which part of the package could stay unchanged?</summary>

The encrypted video can stay as it is if the classmate is authorised to see it. An authorised sender can provide a new protected copy of the content key for that recipient.
</details>

## Cheat card

| piece | job |
|---|---|
| KEM | agree a key from a public key |
| KDF | derive working keys |
| AEAD | protect the data |

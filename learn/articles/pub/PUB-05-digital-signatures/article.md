## The 60-second version

A signature is made with a private key and checked by anyone with the public key. Use **Ed25519**, or RSA-PSS or ECDSA where required. In DSA and ECDSA a repeated or leaky random number reveals the private key. Verification says the key holder signed these bytes, nothing more.

![The signer uses the private key and anyone checks with the public key.](img/idea.svg)

## Use this when

You verify software, certificates, tokens or signed messages.

**Not this topic:** shared-key tags are [[HSH-03]].

### What exactly did the author sign?

A teacher signs a worksheet. You change the font and save it again. The words look identical, yet verification of the new file fails. Why?

The signature covered a particular sequence of bytes. Saving the font change altered that sequence. Even a change invisible on screen can matter if the file format stores new metadata. To check the teacher's signature, keep the original file and verify the exact representation covered by the signing format.

## When you're stuck on a problem like this

Ask what exactly was signed, which key is trusted and why, and how the random number is made. Also ask what happens to a signature that is valid but old.

<details class="answer">
<summary>An author signs a claim that the moon is made of cheese. What would successful verification establish?</summary>

It supports the connection between those exact words and the signing key. Establishing who controls the key and whether the statement is true require other evidence. A signature cannot turn an error into a fact.
</details>

## Cheat card

| scheme | note |
|---|---|
| Ed25519 | default, no random number at signing |
| ECDSA | nonce must be secret and unique |
| RSA-PSS | safe RSA form |
| DSA | not for new signatures |

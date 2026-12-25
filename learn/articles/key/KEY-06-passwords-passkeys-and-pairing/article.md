## The 60-second version

Store passwords only as **salted, slow, memory-hard** hashes (Argon2id). Better, use **passkeys**: a key pair per site, so there is nothing to steal from the server and a fake site gets nothing useful. One-time codes help but can be phished. Pairing devices with short codes needs a protocol designed for it.

![The password and a random salt go through a slow function and only the result is stored.](img/idea.svg)

## Use this when

You build or judge any login, recovery or device set-up.

**Not this topic:** key storage in chips is [[KEY-07]].

### What stays on the device?

A student registers a passkey for a class portal. Later the portal sends a fresh challenge. Which part of the credential does the portal need to keep so it can check the reply?

The portal stores a public key. The authenticator uses the private key to sign data tied to the challenge and the site. A fingerprint or device PIN can authorise that local operation. The portal can verify the result without receiving the student's fingerprint or learning the device PIN.

## When you're stuck on a problem like this

Ask three questions: what if the database leaks, what if the user types into a fake page, what if the phone is lost?

<details class="answer">
<summary>Does a server have to learn the device PIN when someone uses a passkey?</summary>

No. A local check can authorise the authenticator to perform a signing operation. The server verifies the resulting response with the registered public key. The device PIN stays on the local side of that boundary.
</details>

## Cheat card

| job | use |
|---|---|
| store passwords | Argon2id (or scrypt, bcrypt) |
| second factor | passkey, else TOTP |
| phishing resistance | passkeys |
| password login without sending it | OPAQUE |

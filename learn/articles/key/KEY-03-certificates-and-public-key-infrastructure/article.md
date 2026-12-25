## The 60-second version

A **certificate** is a signed statement: this public key belongs to this name, between these dates, for these uses. Your system trusts a list of **root** authorities, and checks a chain from the site back to one of them. A valid padlock means the connection reaches the holder of that name's key. It does not mean the site is honest.

![A root signs an intermediate, which signs the certificate of a site.](img/idea.svg)

## Use this when

You set up HTTPS, meet a certificate error or decide whom software should trust.

**Not this topic:** how the connection uses it is [[KEY-04]].

### Who vouches for the school website?

A school presents a certificate issued by an intermediate authority. Your device already trusts a root authority. Why does the school also send the intermediate certificate?

The intermediate connects the school certificate to a trust anchor the device already knows. Picture three cards arranged in a chain. The browser verifies the links and checks conditions such as dates and the requested hostname. A valid chain for the library's name still would not establish the identity of a different school website.

## When you're stuck on a problem like this

Check in order: name, dates, chain to a trusted root, permitted use, revocation, signature algorithm.

<details class="answer">
<summary>A certificate is valid for the library. Does it also cover every school service?</summary>

Check the names specified in the certificate. Sharing an owner, building or server does not automatically put another hostname within its scope. The requested name is part of the verification decision.
</details>

## Cheat card

| field | question |
|---|---|
| subject alternative name | is it the site I asked for? |
| validity | is today inside? |
| issuer | does the chain reach a root? |
| basic constraints | may this key sign others? |

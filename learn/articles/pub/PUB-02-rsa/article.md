## The 60-second version

Pick primes $p, q$, set $n = pq$, choose $e$, compute $d$ with $ed \equiv 1$. Encrypt $c = m^e$, decrypt $m = c^d$. Bare RSA is unsafe in many ways. Use OAEP for encryption, PSS for signatures, and prefer newer methods.

![Anyone raises the message to the public exponent and only the holder of the private exponent reverses it.](img/idea.svg)

## Use this when

You meet certificates, old protocols or a puzzle with $n$, $e$ and $c$.

**Not this topic:** signatures are detailed in [[PUB-05]].

### Which RSA key belongs where?

A publisher signs a release and thousands of readers check it. Who needs to keep a secret? Now imagine a reader wants to send a confidential report to the publisher.

For signing, the publisher keeps the signing key private and distributes the verification key. For confidential delivery, a reader uses the publisher's public encryption key and the publisher keeps the decryption key private. These are distinct schemes with different rules. Label the purpose before choosing a library operation.

## When you're stuck on a problem like this

Check for: small factors, close primes, shared primes, tiny e with no padding, small d, the same n with two e, an error message that differs. Try the cheap checks before any heavy factoring.

<details class="answer">
<summary>A thousand readers verify a publisher's signature. How many readers need the publisher's private signing key?</summary>

Zero. Each reader needs an authentic copy of the verification key and the signed material. Keeping the signing capability with the publisher lets readers check a release without gaining the power to issue one.
</details>

## Cheat card

| flaw | result |
|---|---|
| shared prime | gcd factors both |
| e = 3, three receivers | cube root |
| small d | continued fractions |
| padding errors | decrypt by queries |

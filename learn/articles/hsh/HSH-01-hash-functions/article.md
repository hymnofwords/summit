## The 60-second version

A cryptographic hash turns any data into a short **digest**. It should be hard to find an input for a digest, a second input with the same digest, or any two that collide. Use SHA-256 or SHA-3. A bare hash is not a seal: it has no key.

![Any amount of data goes through a hash function and comes out as a short fixed value.](img/idea.svg)

## Use this when

You fingerprint files, commit to a value or prove an item is in a list.

**Not this topic:** passwords need a slow, salted function, covered later.

### Checking a downloaded textbook

Your teacher publishes a digest through a trusted class portal. You download the textbook from a mirror and compute its digest. The two values differ. What have you learned?

The bytes differ from the version the teacher described, assuming you used the same hash function. The digest cannot tell you whether the mirror has an older edition or the download was interrupted. Check the edition and source before drawing a conclusion about the cause.

## When you're stuck on a problem like this

Ask which property breaks the design if it fails, then check the length against it.

<details class="answer">
<summary>You rename a file without editing it. Should a digest of its contents change?</summary>

No. The filename is separate from the bytes fed into this calculation. A digest of an archive containing that file could change because the archive may store the filename alongside the contents.
</details>

## Cheat card

| property | cost for n bits |
|---|---|
| pre-image | 2^n |
| second pre-image | 2^n |
| collision | 2^(n/2) |

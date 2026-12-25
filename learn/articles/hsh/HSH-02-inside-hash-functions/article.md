## The 60-second version

SHA-2 chains a **compression function** over blocks (Merkle–Damgård). SHA-3 is a **sponge** that absorbs input into a big state and squeezes output. MD5 and SHA-1 are broken for collisions. SHA-2 and SHA-3 stand.

![A chain of compression steps and a sponge that absorbs then squeezes.](img/idea.svg)

## Use this when

You want to see why length extension happens or why old hashes were dropped.

**Not this topic:** keyed seals are [[HSH-03]].

### Why a large file fits through a small buffer

A backup program reads a video in pieces and updates a running hash. Does it need to keep the whole video in memory until the end?

A streaming hash interface keeps a running state and any unfinished input it needs. Each update continues from the previous one. Finalising once after the last piece gives the digest for the complete byte sequence. Finalising every piece separately would instead give a list of individual digests, a different result with a different meaning.

## When you're stuck on a problem like this

MD5 or SHA-1 in a signature or certificate: replace it. For new work pick SHA-256 unless a standard you follow asks for something else, and take it from a maintained library.

<details class="answer">
<summary>A file arrives in pieces of three and five bytes. Another copy arrives as eight bytes at once. Should the final digest agree?</summary>

Yes, provided the eight bytes are identical and in the same order. The update calls describe delivery boundaries. A streaming hash finalised once at the end sees one continuous message.
</details>

## Cheat card

| function | build | status |
|---|---|---|
| MD5 | chain | broken |
| SHA-1 | chain | broken, being retired |
| SHA-256 | chain | fine |
| SHA3-256 | sponge | fine |

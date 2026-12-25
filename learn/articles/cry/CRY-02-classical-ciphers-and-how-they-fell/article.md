## The 60-second version

Old ciphers do three things: **hide** that a message exists, **replace** letters, or **move** letters. Each falls because something of the plaintext shows through.

| method | what leaks |
|---|---|
| steganography | the low bits look wrong |
| substitution | letter and pair frequencies |
| Vigenère | the repeat length |
| transposition | letter counts stay normal |
| rotor machine | design quirks and operator habits |
| repeating XOR | the repeat length, known headers |

![Ciphertext goes into counting, finding the period and using a guess, and the key comes out.](img/attacks.svg)

## Use this when

You meet a puzzle cipher, a capture-the-flag task or a program with home-made "encryption". Or you want to understand why modern ciphers mix substitution and movement many times over.

**Not this topic:** ciphers you should actually use are in [[CRY-01]]'s map.

### Reading a museum label

An exhibit shows a handwritten message, a wheel with two alphabets and a second sheet of unfamiliar letters. Which part is the rule, and which part is the setting for this particular letter?

The instructions for using the wheel describe the cipher. The agreed starting alignment supplies the key. The first sheet contains plaintext and the second contains ciphertext. A different pair of correspondents could use the same instructions with their own setting. Separating those roles makes old descriptions much easier to follow.

## When you're stuck on a problem like this

1. Count the letters. Normal English counts mean letters were moved. Shifted counts mean they were replaced. Flat counts mean several alphabets.
2. For flat counts, find the period with the index of coincidence.
3. For bytes, try XOR with a short key, and look for known file headers.
4. Guess a likely word and test where it can sit.

<details class="answer">
<summary>A visible envelope contains an unreadable message. What can a passer-by still learn?</summary>

They can see that a message exists and may learn who received it. Encryption concerns the contents. Steganography asks the separate question of whether an observer can tell there is a message at all.
</details>

## Cheat card

| clue | number |
|---|---|
| index of coincidence, English | about 0.066 |
| index of coincidence, random letters | about 0.038 |
| XOR undoes itself | p ⊕ k ⊕ k = p |
| Enigma | a letter never encrypts to itself |

Toy code in these lessons is for learning, not for protecting data.

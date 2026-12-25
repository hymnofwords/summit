---
id: CRY-02.05
title: "Rotor machines and Enigma"
level: L3
hard: false
prereqs: [CRY-02.03]
cues: ["rotor machine", "Enigma", "how was Enigma broken", "plugboard", "reflector", "crib"]
---

In the 1920s machines automated the polyalphabetic idea. A **rotor** is a wheel wired to give a fixed substitution. It turns after each letter, so the substitution keeps changing. With several rotors stepping like a car's mileage counter, three rotors give a period of about $26^3 = 17\,576$ letters. Messages are far shorter, so the simple repeat of [[CRY-02.03]] never shows.

German **Enigma** had three rotors chosen from five, a **plugboard** that swapped pairs of letters, and a **reflector** that sent the signal back through the rotors. The reflector made encryption and decryption the same operation. It also meant that **no letter could ever encrypt to itself**. That was fatal.

#### Example problem E1: place a crib

A **crib** is a piece of plaintext you expect, such as WETTER (weather). Because no letter maps to itself, any position where the crib and the ciphertext share a letter in the same place is impossible.

```python
def possible(cipher, crib):
    return [i for i in range(len(cipher) - len(crib) + 1)
            if all(a != b for a, b in zip(cipher[i:], crib))]

print(possible('QFZWRWIVTYRESXBFOGKUHQBAISE', 'WETTER'))
```

```output
[0, 1, 2, 4, 8, 9, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21]
```

Each position removed is work saved. The British bombe then searched rotor settings for those that fit the crib.

### A small rotor machine

```python
A = 'ABCDEFGHIJKLMNOPQRSTUVWXYZ'
ROTORS = ['EKMFLGDQVZNTOWYHXUSPAIBRCJ', 'AJDKSIRUXBLHWTMCQGZNPYFVOE', 'BDFHJLCPRTXVZNYEIWGAKMUSQO']
REFLECT = 'YRUHQSLDPXNGOKMIEBFZCWVJAT'

def run(text, start):
    pos, out = list(start), []
    for ch in text:
        pos[2] = (pos[2] + 1) % 26
        if pos[2] == 0:
            pos[1] = (pos[1] + 1) % 26
            if pos[1] == 0:
                pos[0] = (pos[0] + 1) % 26
        x = A.index(ch)
        for w, p in zip(ROTORS[::-1], pos[::-1]):
            x = (A.index(w[(x + p) % 26]) - p) % 26
        x = A.index(REFLECT[x])
        for w, p in zip(ROTORS, pos):
            x = (w.index(A[(x + p) % 26]) - p) % 26
        out.append(A[x])
    return ''.join(out)

c = run('AAAAAAAAAA', (0, 0, 0))
print(c)
print(run(c, (0, 0, 0)))
```

```output
BDZGOWCXLT
AAAAAAAAAA
```

Ten A's give changing letters and never an A. The same function decrypts. This is simplified: real Enigma stepped slightly differently and had ring settings and a plugboard.

### How it fell

Polish mathematicians (Rejewski and colleagues) broke it first and shared their work. British teams at Bletchley Park, with Turing and Welchman, built machines to search settings. The mathematics mattered, and so did operator habits: predictable weather reports, repeated greetings, lazy choices of start positions. Good machines used badly leak.

> [!watch] Blaming only the machine
> Procedure and people gave the analysts their way in.

> [!watch] Designing a cipher where some output is impossible
> Every "never" removes keys or positions for the attacker.

### Check yourself

<details class="answer">
<summary>Why can a crib be ruled out at some positions?</summary>

Enigma never encrypts a letter to itself.
</details>

<details class="answer">
<summary>What does the reflector give the operator?</summary>

The same setting both encrypts and decrypts.
</details>

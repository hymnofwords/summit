---
id: ARC-01.01
title: "Bits, bytes and number bases"
level: L0
hard: false
prereqs: []
cues: ["binary numbers", "what is a bit", "what is a byte", "hexadecimal", "convert decimal to binary", "convert binary to decimal", "place value in base 2", "kilobyte and kibibyte", "why computers use binary", "0x prefix", "how many values fit in n bits", "octal", "number base conversion", "nibble", "most significant bit"]
---

> [!story] The lighthouse keeper's code
> A lighthouse keeper wants to send numbers to a friend across a bay. She has no voice that carries and no paper that flies. She has eight shutters in a row, and each shutter is open or closed. Before they part, the two friends agree what each shutter is worth: the one on the right is worth 1, the next 2, then 4, then 8, and so on up to 128. To send 73 she opens the shutters worth 64, 8 and 1. Her friend adds what he can see. Nothing but light and dark has crossed the water, yet any number up to 255 can be sent.

A computer is in the same position as the keeper. Inside it are billions of tiny switches. Each one is off or on. There is no switch that means "seven" and no switch that means "the letter A". Everything you have ever seen on a screen, a photo, a song, a bank balance, this sentence, is stored as long rows of those two states.

This section answers one question: how do you get from switches to numbers? Once you can do that, the rest of computing is a series of agreements about what a particular number stands for.

### The picture: a row of shutters

> [!picture] Eight shutters, each worth twice the next
> The keeper's shutters behave exactly like the bits of a byte.
>
> | At the lighthouse | In the computer |
> |---|---|
> | one shutter, open or closed | one **bit**, written 1 or 0 |
> | a row of eight shutters | one **byte** |
> | the agreed worth of each shutter | the **place value**: 1, 2, 4, 8, 16, 32, 64, 128 |
> | adding up the open shutters | reading the byte as an unsigned number |
> | adding a ninth shutter | doubling how many numbers can be sent |
> | the agreement made beforehand | the **type**: the rule for what the bits mean |
>
> **Where the picture breaks.** The keeper's shutters are looked at by a person who knows the plan. Memory holds only bits. Nothing in a byte records whether it is a number, a letter or part of a picture. The program has to know.

![Eight switches in a row labelled 128, 64, 32, 16, 8, 4, 2 and 1. The switches worth 64, 8 and 1 are lit, and they add up to 73.](img/switches.svg)

The picture shows the byte `01001001`. Read it from left to right: nothing at 128, one at 64, nothing at 32 or 16, one at 8, nothing at 4 or 2, one at 1. The total is 73.

### Why two states and not ten

People count in tens, so it is natural to ask why a machine does not. A switch could in principle hold ten different voltages, one for each digit. The difficulty is noise. Wires pick up interference, parts warm up, and a signal that left as 3.0 volts may arrive as 3.2.

With ten levels squeezed into a few volts, neighbouring levels are close together and a small disturbance turns a 3 into a 4. With two levels there is a wide no-man's-land between them. Anything low is 0 and anything high is 1. A signal can be quite badly damaged and still be read correctly, and each circuit that reads it sends out a fresh, clean copy.

So two is not chosen because mathematics likes it. It is chosen because it survives the real world.

### Reading a number in base 2

You already know a place-value system. The number 305 means three hundreds, no tens and five ones. Each place is worth ten times the place to its right.

Base 2, called **binary**, follows the same rule with 2 instead of 10. Each place is worth twice the place to its right, and the only digits are 0 and 1. A digit in binary is called a **bit**, short for binary digit.

| place | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
|:--|--:|--:|--:|--:|--:|--:|--:|--:|
| worth | 128 | 64 | 32 | 16 | 8 | 4 | 2 | 1 |

The leftmost bit has the largest value and is called the **most significant bit**. The rightmost is the **least significant bit**. The least significant bit alone tells you whether a number is odd or even, because every other place is worth an even amount.

#### Worked example: binary to decimal

What is `11001`?

1. Write the worths above the bits, from the right: 16, 8, 4, 2, 1.
2. Keep the worths that sit above a 1: 16, 8 and 1.
3. Add them: 16 + 8 + 1 = 25.

So `11001` in binary is 25.

#### Worked example: decimal to binary

Write 156 in binary. Take the largest place that fits, subtract it, and repeat.

| left to make | place | does it fit? | bit |
|--:|--:|:--|:-:|
| 156 | 128 | yes, 28 left | 1 |
| 28 | 64 | no | 0 |
| 28 | 32 | no | 0 |
| 28 | 16 | yes, 12 left | 1 |
| 12 | 8 | yes, 4 left | 1 |
| 4 | 4 | yes, 0 left | 1 |
| 0 | 2 | no | 0 |
| 0 | 1 | no | 0 |

Reading the last column from top to bottom gives `10011100`. Check it backwards: 128 + 16 + 8 + 4 = 156.

There is a second method that works from the right. Divide by 2 again and again, and write down each remainder. The first remainder is the least significant bit, so read the remainders from last to first. For 13: 13 gives 6 remainder 1, then 6 gives 3 remainder 0, then 3 gives 1 remainder 1, then 1 gives 0 remainder 1. Read upwards: `1101`.

> [!why] Why the remainders are the bits
> Any number is twice something, plus 0 or 1. That last 0 or 1 is exactly the bit in the ones place, because every other place is a multiple of 2. Halving the number slides every remaining bit one place to the right, so the next remainder is the next bit. The process stops when nothing is left.

### How many values fit

With one bit you can say two things. With two bits you can say four: `00`, `01`, `10`, `11`. Each extra bit doubles the count, because all the old patterns can appear after a 0 and again after a 1.

So `n` bits give $2^n$ different patterns. If they stand for whole numbers starting at zero, the largest is $2^n - 1$.

| bits | patterns | largest unsigned value | you meet it as |
|--:|--:|--:|:--|
| 1 | 2 | 1 | true or false |
| 8 | 256 | 255 | a byte; one colour channel |
| 16 | 65 536 | 65 535 | a network port number |
| 32 | 4 294 967 296 | 4 294 967 295 | an `unsigned int`; an IPv4 address |
| 64 | about 1.8 × 10^19 | about 1.8 × 10^19 | a `uint64_t`; a modern memory address |

A handy rule of thumb: ten bits are about a thousand, because $2^{10} = 1024$. So twenty bits are about a million and thirty bits are about a billion.

### Hexadecimal: binary for humans

Long rows of bits are hard to read. Count the digits of `11010110101101001110` and you will lose your place. Programmers therefore write bits in groups of four.

Four bits have 16 patterns, so each group needs one symbol out of 16. The digits 0 to 9 give ten of them, and the letters A to F give the other six. This is base 16, called **hexadecimal** or hex.

| binary | hex | decimal | binary | hex | decimal |
|:--|:-:|--:|:--|:-:|--:|
| 0000 | 0 | 0 | 1000 | 8 | 8 |
| 0001 | 1 | 1 | 1001 | 9 | 9 |
| 0010 | 2 | 2 | 1010 | A | 10 |
| 0011 | 3 | 3 | 1011 | B | 11 |
| 0100 | 4 | 4 | 1100 | C | 12 |
| 0101 | 5 | 5 | 1101 | D | 13 |
| 0110 | 6 | 6 | 1110 | E | 14 |
| 0111 | 7 | 7 | 1111 | F | 15 |

![The byte 0100 1001 split into two groups of four bits. The left group reads as the hex digit 4 and the right group as 9.](img/hex.svg)

To convert binary to hex, cut the bits into fours **from the right** and translate each group. To go back, replace each hex digit with its four bits. There is no arithmetic at all, which is the whole attraction.

Programming languages mark hex with `0x` in front, so `0x49` is 73 and `0x2F` is 47. Binary is often written with `0b`, as in `0b11001`. You will see hex in memory addresses, in colour codes such as `#FF8800`, and in error reports.

There is also **octal**, base 8, which groups bits in threes. You meet it mainly in Unix file permissions, where `755` means three groups of three bits.

### Bytes and the big units

Eight bits make a **byte**, the smallest amount that memory normally hands out an address for. Half a byte, four bits, is sometimes called a **nibble**, and it is exactly one hex digit.

Larger amounts come in two flavours, and mixing them up causes real confusion.

| name | symbol | bytes | used by |
|:--|:--|--:|:--|
| kilobyte | kB | 1000 | disk makers, network speeds |
| kibibyte | KiB | 1024 | memory, most file managers |
| megabyte | MB | 1000 000 | disks and downloads |
| mebibyte | MiB | 1 048 576 | memory |
| gigabyte | GB | 10^9 | disks |
| gibibyte | GiB | 2^30 | memory |

This is why a disk sold as 1 TB shows up as about 931 on your computer: the maker counts in powers of ten, and the system counts in powers of 1024 while often still writing "GB".

One more trap: network speeds are usually given in **bits** per second, with a small b. A line of 80 Mb/s moves about 10 megabytes each second, not 80.

### Addition in binary

Adding in binary follows the school method with a smaller table. There are only a few cases:

- 0 + 0 = 0
- 0 + 1 = 1
- 1 + 1 = 10, so write 0 and carry 1
- 1 + 1 + 1 = 11, so write 1 and carry 1

Add `0110` (6) and `0111` (7), working from the right:

```text
  carry   1 1 0
            0 1 1 0      6
          + 0 1 1 1      7
          ---------
            1 1 0 1     13
```

The machine does precisely this, with a small circuit for each column that passes its carry to the next. You will build that circuit in the lesson on logic gates.

A fixed width matters. In four bits, 9 + 8 is `1001 + 1000 = 10001`, which needs five bits. The hardware keeps the low four, `0001`, and the answer appears to be 1. This is **overflow**. The carry that fell off is not an error message. It is silently gone unless the program checks for it.

### Bits as a set of yes-or-no answers

A byte does not have to be a number at all. It can hold eight separate answers. A program that records which days of the week a shop is open needs seven yes-or-no values, and seven bits of one byte hold them.

#### Example: a week in one byte

Give Monday the worth 1, Tuesday 2, Wednesday 4, and so on up to Sunday at 64. A shop open on Monday, Wednesday and Saturday stores 1 + 4 + 32 = 37, which is `0010 0101`.

To ask "is it open on Wednesday?", keep only the Wednesday bit and see whether anything is left. The operation is called **AND**: a result bit is 1 only when both input bits are 1.

```text
    0010 0101     the shop
AND 0000 0100     Wednesday
    ---------
    0000 0100     not zero, so it is open
```

To open the shop on Tuesday as well, use **OR**, where a result bit is 1 when either input bit is 1. The byte becomes `0010 0111`. Programmers call a number used this way a **bit mask**. File permissions, network flags and game states are all stored like this, because it is compact and testing a flag takes a single instruction.

You can also move all the bits sideways. **Shifting left** by one place doubles an unsigned number, provided nothing falls off the top, because every bit now sits where it is worth twice as much. Shifting right halves it and drops the remainder. That is why `1 << 10` is a quick way to write 1024.

### Common mistakes

> [!watch] Reading the places from the wrong end
> The place worth 1 is on the **right**. Reading `110` from the left as 1 + 2 = 3 gives the wrong answer; it is 4 + 2 = 6.

> [!watch] Cutting hex groups from the left
> `110101` must be grouped as `11 0101`, giving `0x35`. Grouping from the left as `1101 01` gives nonsense. Pad with zeros on the **left** until the length is a multiple of four.

> [!watch] Believing the largest value equals the number of values
> Eight bits give 256 patterns but the largest unsigned value is 255, because one pattern is needed for zero. The same off-by-one appears in every width.

> [!watch] Treating a leading zero as decoration in code
> In C and C++, a literal that starts with `0` is octal. `010` means eight, not ten. Writing `int code = 0123;` stores 83.

> [!watch] Confusing Mb with MB
> A small b is a bit and a capital B is a byte. They differ by a factor of eight, which turns a fast-looking connection into a slow download.

### Check yourself

<details class="answer">
<summary>What is 10110 in decimal?</summary>

The worths are 16, 8, 4, 2, 1. The ones sit above 16, 4 and 2, giving 22.
</details>

<details class="answer">
<summary>Write 2026 in hexadecimal. Start from the largest power of 16 that fits.</summary>

`0x7EA`. 2026 is 7 × 256 = 1792 with 234 left, then 14 × 16 = 224 with 10 left. Fourteen is E and ten is A.
</details>

<details class="answer">
<summary>How many different values can 12 bits hold?</summary>

$2^{12} = 4096$. As unsigned numbers they run from 0 to 4095.
</details>

<details class="answer">
<summary>Without converting to decimal, is 1011 0110 odd or even?</summary>

Even. The last bit is 0, and every other place is worth an even number.
</details>

<details class="answer">
<summary>A byte holds 0xF0. What happens to the value if you shift all its bits one place to the right?</summary>

`1111 0000` becomes `0111 1000`. The value halves, from 240 to 120. Shifting right by one is division by 2 with the remainder dropped.
</details>

<details class="answer">
<summary>Why can the same byte be both the number 65 and the letter A?</summary>

Because meaning is not stored. The byte is `0100 0001`. A program that treats it as a number shows 65; one that treats it as text shows A.
</details>

### Change one thing

Take the byte `0100 1001` from the first picture and flip only its leftmost bit. Before you work it out, guess how much the value changes. It becomes `1100 1001`, which is 73 + 128 = 201 as an unsigned number. Flip only the rightmost bit instead and it moves by just 1.

One bit can matter a little or enormously, depending on where it sits. That is why a single damaged bit in storage can be harmless in a photograph and disastrous in a bank balance, and why the next lessons care so much about what each position means.

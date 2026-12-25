---
id: ARC-01.04
title: "Text, pictures and sound as numbers"
level: L0
hard: false
prereqs: [ARC-01.01]
cues: ["ASCII", "Unicode", "UTF-8", "code point", "character encoding", "garbled characters mojibake", "how images are stored", "pixels and RGB", "colour depth", "how sound is stored", "sample rate", "bit depth", "compression lossless and lossy", "file format", "endianness", "magic number"]
---

> [!story] The telegraph office
> A telegraph clerk can send only dots and dashes down the wire. Yet the message that arrives says MEET AT NOON. The office and the far office share a code book: this pattern is M, that one is E. A clerk in another country with a different code book would receive the same dots and dashes and write down nonsense. The wire did its job perfectly. The disagreement was about the book.

You now know that a computer stores only bits, and that bits can be read as whole numbers or as fractions. Text, pictures, music and video are all built on top of those numbers. Each kind of file is a **code book**: an agreement about which number stands for what.

When a program uses the wrong book, you see it: `cafÃ©` instead of `café`, a picture with swapped colours, or a sound that plays as a screech.

### The picture: a shared code book

> [!picture] Sender, book, receiver
> Every file format works like the two telegraph offices.
>
> | At the telegraph office | In the computer |
> |---|---|
> | the code book | the **encoding** or file format |
> | the clerk who writes the wire message | the program that saves the file |
> | the wire | storage or a network: bytes only |
> | the clerk at the far end | the program that opens the file |
> | using the wrong book | garbled text, or "file is corrupted" |
> | a label on the message saying which book | a file header, extension or declared character set |
>
> **Where the picture breaks.** A telegraph code maps one letter to one pattern. Pictures and sound formats often compress, so one pattern may stand for a whole run of values, or for an approximation that was never in the original.

### Text: from ASCII to Unicode

The earliest widely shared book is **ASCII**. It uses 7 bits, giving 128 codes: the English letters, the digits, punctuation and some control codes such as "new line".

| character | decimal | hex |
|:--|--:|:--|
| space | 32 | 20 |
| `0` | 48 | 30 |
| `A` | 65 | 41 |
| `a` | 97 | 61 |
| new line | 10 | 0A |

Three patterns are worth knowing. The digits run in order from 48, so the value of a digit character `c` is `c - '0'`. The capital letters run in order from 65. Each small letter is its capital plus 32, which is a single bit.

ASCII has no `é`, no `₹` and no Chinese. For years different regions used the spare 128 codes of a byte in different ways, and a file written in one country looked broken in another.

**Unicode** fixed the naming problem. It gives every character in every writing system its own number, called a **code point**, written like `U+0041` for A or `U+20B9` for the rupee sign. There is room for more than a million.

Unicode only assigns numbers. A second rule, the **encoding**, says how to turn a number into bytes.

### UTF-8

**UTF-8** is the encoding used by nearly every web page. It spends one byte on the ASCII characters and more only when it has to.

| code points | bytes | pattern of the bytes |
|:--|--:|:--|
| U+0000 to U+007F | 1 | `0xxxxxxx` |
| U+0080 to U+07FF | 2 | `110xxxxx 10xxxxxx` |
| U+0800 to U+FFFF | 3 | `1110xxxx 10xxxxxx 10xxxxxx` |
| U+10000 to U+10FFFF | 4 | `11110xxx 10xxxxxx 10xxxxxx 10xxxxxx` |

The `x` places hold the bits of the code point. The leading ones of the first byte say how many bytes the character uses. Every following byte starts with `10`, so a program that lands in the middle of a character can tell, and can skip forward to the next start.

![The letter H is one byte 48, the letter i is one byte 69, and the rupee sign is three bytes E2 82 B9.](img/utf8.svg)

#### Worked example: encoding é

`é` is U+00E9, which is 233.

1. 233 is above 127, so it needs two bytes.
2. Write 233 in 11 bits: `00011 101001`.
3. Fill the pattern: `110 00011` and `10 101001`.
4. The bytes are `C3 A9`.

A program that reads those two bytes with an old one-byte code book shows two characters, `Ã©`. That is exactly the garbled text you have seen.

> [!why] Why UTF-8 took over
> Any pure ASCII file is already a valid UTF-8 file, so old data did not need converting. No byte inside a multi-byte character can be mistaken for an ASCII character, so old programs that search for `/` or a new line still work. And there is no question about byte order.

A consequence that surprises people: **the length of a string in bytes is not the number of characters**. `héllo` has five characters and six bytes. Emoji can use four bytes, and some visible symbols are several code points joined together.

### Pictures: a grid of numbers

A picture on a screen is a grid of small squares called **pixels**. To store it you store a number for each pixel, row after row.

![An eight by eight black and white face, with each row also written as eight bits, in hex and in decimal.](img/picture.svg)

In the picture above each pixel is one bit, so each row of eight pixels is one byte. A grey picture usually uses one byte per pixel: 0 is black, 255 is white.

Colour is made by mixing three lights: **red, green and blue**. Each gets a byte, so a pixel is 3 bytes, about 16.7 million colours. Web colour codes are exactly those three bytes in hex: `#FF8800` is full red, about half green and no blue, which is orange. A fourth byte, **alpha**, often records how see-through the pixel is.

#### Example: the size of a photo

A photo 4000 pixels wide and 3000 tall has 12 million pixels. At 3 bytes each that is 36 million bytes. Yet the photo file on your phone is perhaps 3 million. The difference is compression.

### Sound: measurements over time

Sound is pressure in the air that rises and falls. A microphone turns it into a voltage, and the computer measures that voltage at regular moments. Each measurement is a **sample**.

Two settings describe the recording.

- **Sample rate:** how many measurements per second. CD audio uses 44 100.
- **Bit depth:** how many bits per measurement. CD audio uses 16.

> [!why] Why 44 100 measurements per second
> To capture a wave you need at least two samples in each of its cycles. People hear up to about 20 000 cycles per second, so the rate must be above 40 000. The extra room makes it practical to filter out higher frequencies first.

One second of stereo CD sound is 44 100 × 2 bytes × 2 channels = 176 400 bytes, about 10 million bytes a minute.

Video combines both: many pictures per second plus sound. Raw video is so large that compression is unavoidable.

### Compression in two kinds

**Lossless** compression keeps every bit of information. It finds repetition and describes it more briefly. "AAAAAAAA" can be stored as "8 × A". ZIP, PNG and FLAC work this way. Opening the file gives back exactly what you saved.

**Lossy** compression throws away what people are unlikely to notice: fine colour detail, very quiet sounds hidden behind loud ones. JPEG, MP3 and most video formats work this way. The files are far smaller, but each save loses a little more, and the original cannot be recovered.

So keep your master copy of a picture in a lossless format, and export lossy copies from it.

### Knowing which book to use

How does a program know whether bytes are a PNG or a song? Often the file starts with a fixed signature, sometimes called a **magic number**.

| file | first bytes (hex) |
|:--|:--|
| PNG picture | `89 50 4E 47` |
| PDF document | `25 50 44 46`, which spells `%PDF` |
| ZIP archive | `50 4B 03 04`, which starts with `PK` |

The extension in the name, such as `.png`, is only a hint. Renaming a file does not change its bytes.

### Metadata: the label inside the file

Many formats carry facts about the content next to the content itself. A photo can record its width, height, the camera used and even the place it was taken. A song can hold its title and artist. This is **metadata**. It is worth knowing about for two reasons. Programs need it to decode the file, and you may not want to share all of it: a holiday picture can reveal where you live.

### Byte order

A number that needs several bytes can be stored in two orders. The value `0x12345678` may be stored as `12 34 56 78`, called **big-endian**, or as `78 56 34 12`, called **little-endian**. Most desktop and phone processors are little-endian. Network protocols usually send big-endian. Programs that read binary files must know which order the format uses.

### Reading a file by its bytes

It is worth seeing once that a file really is nothing but bytes. Suppose a text file contains the two lines `A1` and `B2`, saved on a Unix-like system. A tool that shows bytes in hex would print this:

```text
41 31 0A 42 32 0A
```

`41` is A, `31` is the digit 1 and `0A` ends the line. Windows programs often end a line with two bytes, `0D 0A`, so the same text saved there is two bytes longer. This difference is why a file moved between systems sometimes shows as one long line, or with a stray symbol at the end of every line.

#### Example: the number 1234 as text and as binary

Stored as **text**, 1234 is four bytes, one for each digit: `31 32 33 34`. A person can read it, and any program that understands text can open it.

Stored as a **binary** 32-bit integer, little-endian, it is also four bytes: `D2 04 00 00`. A program can use it at once with no conversion, but a person sees nonsense in a text editor.

The choice between the two is a real design decision. Text formats such as CSV and JSON are easy to inspect and to move between programs. Binary formats are smaller and faster for large numbers of values, and need a written description of the layout. Big numbers make the difference plain: 4 000 000 000 takes ten bytes as text and four as an unsigned integer.

### Common mistakes

> [!watch] Counting characters with the byte length
> A string function that returns bytes gives 6 for `héllo`. Cutting a string at a byte position can split a character in half.

> [!watch] Guessing the encoding
> If you do not record that a file is UTF-8, another program may read it with an old code page. State the encoding when writing and reading text.

> [!watch] Saving a JPEG again and again
> Each save discards a bit more detail. Edit from the original and export once.

> [!watch] Treating the extension as the truth
> A file named `photo.png` may contain something else. Check the first bytes when it matters, especially for uploads.

> [!watch] Ignoring byte order in binary files
> Reading little-endian data as big-endian turns 1 into 16 777 216.

### Check yourself

<details class="answer">
<summary>What is the difference between a code point and an encoding?</summary>

A code point is the number Unicode gives a character. An encoding, such as UTF-8, is the rule that turns that number into bytes.
</details>

<details class="answer">
<summary>How many bytes does the word Hi use in UTF-8, and what are they?</summary>

Two: `48 69`. Both letters are ASCII.
</details>

<details class="answer">
<summary>A grey picture is 100 by 50 pixels. How many bytes is it before compression?</summary>

5000, one byte per pixel.
</details>

<details class="answer">
<summary>Why does every continuation byte in UTF-8 start with 10?</summary>

So that a program can tell it is in the middle of a character, and can find the next character start without reading from the beginning.
</details>

<details class="answer">
<summary>Would you store a logo with flat colours as JPEG or PNG?</summary>

PNG. It is lossless and handles flat areas and sharp edges well. JPEG blurs edges.
</details>

<details class="answer">
<summary>Doubling the sample rate and the bit depth does what to the size?</summary>

It multiplies the size by four: twice as many samples, each twice as big.
</details>

### Change one thing

Take the text `ABC`, stored as `41 42 43`. Add 32 to each byte and predict what you get. It becomes `61 62 63`, which is `abc`. One bit separates each capital from its small letter.

Now add 32 to the bytes of `é`, `C3 A9`. The result `E3 C9` is not valid UTF-8 at all. Arithmetic on bytes only works when you know what each byte means, which is the thread running through this whole topic.

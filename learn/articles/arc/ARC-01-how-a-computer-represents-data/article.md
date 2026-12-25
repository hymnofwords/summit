## The 60-second version

A computer holds only bits: switches that are off or on. Eight bits make a byte. Everything else is an agreement about how to read a row of bits. The same byte can be the number 65, the letter A or one dot of a picture, and nothing in memory says which.

- **Whole numbers** use place values that double: 1, 2, 4, 8 and so on. `n` bits give $2^n$ patterns ([[ARC-01.01]]).
- **Hexadecimal** writes four bits as one symbol from 0 to F, so a byte is two symbols ([[ARC-01.01]]).
- **Negative numbers** use two's complement: the top bit is worth a negative amount. To negate, flip every bit and add one ([[ARC-01.02]]).
- **Fractions** use floating point: a sign, an exponent and a fraction. Most decimal fractions are rounded, so never test them with `==` ([[ARC-01.03]]).
- **Text** is Unicode code points stored as UTF-8 bytes. **Pictures** are grids of numbers. **Sound** is measurements taken many times a second ([[ARC-01.04]]).

When something looks wrong, ask two questions. How many bits does this value have? Which agreement is reading them?

## Use this when

**A total turns negative or suddenly small.** That is overflow: the answer did not fit in the width ([[ARC-01.02]]).

**A comparison of decimals fails though the numbers look equal.** Floating-point rounding ([[ARC-01.03]]).

**Text appears as strange symbols** such as `Ã©`. The bytes were written with one encoding and read with another ([[ARC-01.04]]).

**You need to estimate a size.** Count the items, multiply by the bytes each needs, and remember that compression may shrink the result ([[ARC-01.01]], [[ARC-01.04]]).

**You are reading a memory dump, a colour code or a network field.** It will be in hex ([[ARC-01.01]]).

**You are designing how to store something.** Decide the type, the width and the unit before writing code. A temperature in tenths of a degree, money in pennies and a time in seconds since a fixed date are all whole numbers, and whole numbers do not drift.

**You are reading another program's output.** Ask whether it is text or binary. Text can be opened in an editor. Binary needs the description of its layout, and the byte order.

**Not this topic:** bit tricks for problem solving, such as masks and subsets, are in [[BITS-01]].

The ideas here are the floor under everything else in computer science. A database stores rows as bytes, a network sends bytes, and a processor adds bits. When you read about any of them later, you are reading about a particular agreement for these same switches.

### What does 11111111 mean?

Imagine opening the same byte in two viewers. One reports 255. The other reports negative one. Which viewer lost a bit?

Count the seven places on the right. Together they contribute 127. An unsigned viewer gives the leftmost place a weight of 128, so the total is 255. In eight-bit two's complement that place carries a weight of negative 128, bringing the total to negative one. Both viewers read the same bits. The interpretation supplies the weights.

## When you're stuck on a problem like this

Walk down these checks in order.

1. **What is the type?** Write down its width and whether it is signed. An `int` is usually 32 bits, a `long long` 64 ([[ARC-01.02]]).
2. **What is the largest value the program can reach?** Compare it with the range of the type, including intermediate results such as a product before division ([[ARC-01.02]]).
3. **Are you mixing signed and unsigned?** A negative value compared with a size becomes enormous ([[ARC-01.02]]).
4. **Are decimals involved?** Decide on a tolerance, or switch to integers ([[ARC-01.03]]).
5. **Is it text?** Find out which encoding wrote it, and whether you are counting bytes or characters ([[ARC-01.04]]).
6. **Is it a binary file or a network message?** Check the byte order and the signature at the start ([[ARC-01.04]]).
7. **Print the bits.** Seeing the pattern in hex usually ends the mystery quickly.

### Three small cases

**A counter shows -2147483648 after a busy day.** It reached the largest 32-bit signed value and stepped over the seam. Widen it to 64 bits, or reset it before it gets there.

**A search finds "Zoë" in one file and not in another, though both show the same name.** Unicode can write ë as one code point, or as an e followed by a separate mark that adds the two dots. The bytes differ, so a byte comparison fails. Text that will be compared should first be put into one agreed form, which libraries call normalisation.

**A game stores positions as `float` and objects far from the start begin to shake.** The gap between neighbouring floats grows with distance. Far away, the smallest possible step is large enough to see. Use `double`, or measure positions from a point near the player.

Each case has the same shape. The program did exactly what it was told with the bits it had, and the surprise came from an assumption about what those bits could hold.

### Questions people often ask

**Why is a kilobyte sometimes 1000 and sometimes 1024?** Two habits grew up side by side. Disk and network makers count in powers of ten, as science does. Memory comes in powers of two, so its sizes fell naturally on 1024. The names KiB and MiB were introduced to end the confusion, but not everyone uses them.

**Does a 64-bit computer make numbers more accurate?** Not by itself. The width of the processor mostly decides how much memory it can address and how large an integer it handles in one step. A `double` is 64 bits on a 32-bit machine too.

**Is binary slower for people only, or for machines as well?** Machines do not convert anything to work in binary; it is their native form. The conversion to decimal happens only when a number is shown to a person or read from text.

**Can a computer store an infinite decimal such as pi?** Only an approximation. A `double` keeps about 15 or 16 correct digits of pi. Programs that need more use libraries that store digits in long arrays, trading speed for as much precision as memory allows.

**Do I need to do these conversions by hand at work?** Rarely. A calculator or one line of code converts for you. Doing a few by hand is how you learn to see at a glance that `0xFF` is a full byte and that a power of two is a single 1 followed by zeros.

### Which lesson to open

- You want to convert between bases, or read hex: [[ARC-01.01]].
- A number went negative, or you are choosing an integer type: [[ARC-01.02]].
- Decimals misbehave: [[ARC-01.03]].
- Text, images, audio or files misbehave: [[ARC-01.04]].

A short habit helps more than any rule: before writing a line that multiplies two large numbers, say the largest possible result out loud and check that the type can hold it.

## Cheat card

**Powers worth remembering.** $2^8 = 256$, $2^{10} = 1024$, $2^{16} = 65\,536$, $2^{31} \approx 2.1 \times 10^9$, $2^{32} \approx 4.3 \times 10^9$, $2^{63} \approx 9.2 \times 10^{18}$.

| idea | rule |
|---|---|
| unsigned range of `n` bits | 0 to $2^n - 1$ |
| signed range of `n` bits | $-2^{n-1}$ to $2^{n-1} - 1$ |
| negate | flip the bits, add 1 |
| all ones | -1 in every signed width |
| hex | one symbol per 4 bits, grouped from the right |
| `float` | about 7 significant digits |
| `double` | about 15 significant digits |
| exact fractions | only denominators that are powers of 2 |
| NaN | not equal to itself |
| UTF-8 | 1 byte for ASCII, up to 4 for others |
| raw picture size | width × height × bytes per pixel |
| raw sound size | samples per second × bytes per sample × channels × seconds |

**Safe habits.** Compute a midpoint as `low + (high - low) / 2`. Keep money as whole pennies. Compare computed decimals with a tolerance. Name the encoding when you save text.

**Words to know.**

| word | meaning |
|---|---|
| bit | one switch: 0 or 1 |
| byte | eight bits, the smallest addressed unit |
| most significant bit | the bit worth the most |
| overflow | the true result does not fit the width |
| sign extension | widening by copying the sign bit |
| fraction and exponent | the two numeric fields of a float |
| NaN | the result of an undefined operation |
| code point | the number Unicode gives a character |
| encoding | the rule that turns code points into bytes |
| endianness | the order of the bytes of a larger number |

**A route through the topic.** Read the first lesson and convert a few numbers by hand until it feels routine. Then learn two's complement, because overflow is the most common surprise in real programs. Read floating point before you next compare two decimals. Finish with text and media, which explains most of the strange behaviour seen with files from other people.

**Check you have it.** You should be able to say, without looking: how many values fit in ten bits; how to write -1 in a byte; why 0.1 cannot be stored exactly; and why the word `héllo` is six bytes long. The answers are 1024; `1111 1111`; because ten has a factor of five; and because é takes two bytes in UTF-8.

**The one sentence.** Bits have no meaning until a program supplies it.

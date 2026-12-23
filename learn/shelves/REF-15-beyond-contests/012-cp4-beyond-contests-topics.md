---
id: REF-15.012
title: "Competitive Programming 4 beyond contests: Java and Python in the arena"
level: L8
book: CP4-2
pages: [1, 1]
---

> [!pause] Not needed for contests
> Learn stays with C++. This card helps if a school contest demands Java, if you read someone else's solution, or if you take Python for one task.

*Competitive Programming 4* shows many solutions in several languages. The authors' advice is practical: be at home in **one** language, and know what the others can do better.

> [!picture] Three cars for one tour
> All arrive. The choice depends on the road.
>
> | Garage | Languages |
> |---|---|
> | Racing car: fast, you check the oil yourself | C++ |
> | Estate car: solid, a lot of luggage space, slower to start | Java |
> | Bicycle: parked anywhere, slow on long roads | Python |

### What does what best?

| Task | Good choice | Reason |
| --- | --- | --- |
| Most tasks from `n = 10⁵` on | C++ | speed, STL |
| Huge whole numbers | Python, Java `BigInteger` | built in |
| Dates and weekdays | Java `LocalDate`, Python `datetime` | leap years are done for you |
| Text with patterns | Python, Java `split` and regular expressions | one line instead of twenty |
| Sorted set with neighbours | C++ `set`, Java `TreeSet` | Python has none |
| Short simulation at the start of a contest | whatever you type fastest | time counts |

### Java: the bridge from C++

| C++ | Java |
| --- | --- |
| `vector<int>` | `ArrayList<Integer>`, or better `int[]` |
| `map`, `set` | `TreeMap`, `TreeSet` |
| `unordered_map` | `HashMap` |
| `lower_bound(x)` on a set | `ceiling(x)`; strictly larger: `higher(x)` |
| largest element `≤ x` | `floor(x)` |
| `priority_queue` (largest on top) | `PriorityQueue` (**smallest** on top) |
| `deque`, `stack`, `queue` | `ArrayDeque` |
| `__builtin_popcount(x)` | `Integer.bitCount(x)` |
| `next_permutation` | does not exist: write it yourself |
| `long long` | `long`, constants with `L` |

**Input.** `Scanner` is comfortable and slow. For more than about `10⁵` numbers take a `BufferedReader` with a `StringTokenizer`, or a `StreamTokenizer`. Collect output in a `StringBuilder` and print once: many single `println` calls are the most frequent cause of "time limit exceeded".

**Five traps in Java**

1. **`Integer` compared with `==`.** It compares the objects, not the numbers. For −128 to 127 it usually works by accident, because these are kept ready. For 1000 it fails. Use `equals` or `int`.
2. **`Arrays.sort(int[])` is a quicksort.** Someone can prepare an input that makes it slow. Sorting objects (`Integer[]`) uses a kind of merge sort and is safe. Or shuffle first.
3. **`int` overflow** without any warning, as in C++. But in Java it is defined: it wraps round.
4. **Strings with `+=` in a loop** copy everything each time: `O(n²)`. Take a `StringBuilder`.
5. **Deep recursion.** Start the solution in a new `Thread` with a large stack, for example 256 MB.

A solution with `ArrayList<Integer>` needs several times as much memory as one with `int[]`, because each number is an object of its own. For graphs use arrays: `head`, `next`, `to`.

### Reading someone else's Java solution

You will meet good editorials in Java. The frame is always alike, and you can skip most of it:

- `public class Main { public static void main(String[] args) throws IOException {` corresponds to `int main() {`. The class must have the name that the site demands, usually `Main`.
- `static` in front of everything: functions and arrays belong to the class itself, like global ones in C++.
- `new int[n][m]` creates a table filled with zeros. `int[][] g = new int[n][];` creates rows of different length.
- `for (int x : a)` is the loop over all elements. `a.length` for arrays, `s.length()` for strings, `list.size()` for lists: three spellings for the same thing.
- `a.compareTo(b)` is negative, 0 or positive. A comparator `(x, y) -> x[0] - y[0]` sorts rising by the first entry. The subtraction can overflow; `Integer.compare(x[0], y[0])` is safe.
- There is no `delete`. Memory that nobody points to is collected by itself, now and then, at a cost of a few milliseconds.
- Objects are always passed as references, numbers always as copies. So a function cannot change an `int` of its caller. Many solutions use an array with one element for that.

Read the loops and the recurrence first, not the class names. The idea is the same as in C++.

### BigInteger and BigDecimal

`BigInteger a = new BigInteger("123456789012345678901234567890");` then `a.add(b)`, `a.multiply(b)`, `a.mod(m)`, `a.modPow(e, m)`, `a.modInverse(m)`, `a.gcd(b)`, `a.isProbablePrime(20)`. And reading or printing in another base: `new BigInteger("615", 7).toString(13)` gives `1a7` ([[LNG-11.03]] shows the way by hand).

`BigDecimal` calculates decimals exactly and rounds as you say: useful for money.

**Worked example: 25!** In C++ `long long` ends at 20!. In Java: start with `BigInteger.ONE`, multiply by `BigInteger.valueOf(i)` for `i` from 2 to 25. Result `15511210043330985984000000`, 26 digits. In Python `math.factorial(25)`. In C++ you would write 30 lines of your own ([[ALG-02.01]]). For this one task, changing the language is worth it.

### Python: what the book adds

- **Several values in one line:** `a, b, c = map(int, input().split())`.
- **Exact decimals:** `from decimal import *`, then `Decimal("0.1") + Decimal("0.2") == Decimal("0.3")` is true.
- **`itertools`:** `permutations`, `combinations`, `product`, `accumulate` (prefix sums).
- **Sorting with several keys:** `a.sort(key=lambda t: (-t[1], t[0]))`: second value falling, first rising.
- **PyPy** instead of CPython makes loops of your own often five to twenty times faster. Some modules, such as `numpy`, work badly there.

More on measuring and structures in [[REF-15.010]].

### Changing the language in the middle of a contest

Do it only if all three hold:

1. The task needs something that costs more than 15 minutes in C++, usually big numbers, dates or text.
2. `n` is small enough. For Python count at most about `10⁷` simple steps per second.
3. You have used the language for reading input and printing at least ten times.

In the ICPC, three people share one computer. There it is a good division of work if **one** of the team knows Java or Python well.

### An example decision

"Given two dates, how many days lie between?" Up to 1,000 questions.

- C++: turn a date into a day number, with leap years. About 15 lines, three places for errors.
- Python: `(date(2026, 12, 23) - date(2026, 1, 1)).days` gives 356. One line.

For 1,000 questions the speed does not matter. Python. If there were `10⁶` questions: C++, or Python with everything read at once.

**1. Prediction.** What does Java print for `Integer a = 1000, b = 1000; a == b`?

<details class="answer">
<summary>Answer</summary>

Usually `false`: two different objects. With 100 usually `true`, since small values come from a common store. That makes the error so nasty: the samples pass.

</details>

**2. Transfer.** A Python solution with a sorted set of 200,000 elements is needed, with insertions and "next larger". What now?

<details class="answer">
<summary>Answer</summary>

Read all values first, sort them, and use a Fenwick tree or a union–find over the ranks. If the values are not known before: C++ or Java.

</details>

> [!watch] Switching because of anger
> After the third wrong answer the other language looks tempting. The error is in the idea or in an edge case, and it comes along into the new language.

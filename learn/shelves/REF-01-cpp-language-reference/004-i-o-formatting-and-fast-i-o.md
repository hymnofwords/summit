---
id: REF-01.004
title: "Input, output and formatting"
level: L1
book: TOUR
---

What you need to read any contest input quickly and to print any required format. Lessons: [[LNG-03]], and for the fastest readers [[LNG-20.05]].

### Reading

| Task | Code |
|---|---|
| fast streams | `ios::sync_with_stdio(false); cin.tie(nullptr);` |
| until the input ends | `while (cin >> x)` |
| a whole line | `getline(cin, s)` |
| a line after a number | `cin >> n; cin.ignore(); getline(cin, s);`, or safer `getline(cin >> ws, s)` |
| the words of a line | `stringstream ss(s); while (ss >> w)` |
| one character including spaces | `cin.get(c)` |
| hexadecimal | `cin >> hex >> x;`, afterwards `dec` |
| look without reading | `cin.peek()` |

`cin >> ws` also skips an empty line at the beginning. If empty lines have a meaning, use `cin.ignore()`.

### Printing

| Wanted | Code | Output |
|---|---|---|
| 3 decimals | `cout << fixed << setprecision(3) << 2.0/3` | `0.667` |
| 4 significant digits | `cout << defaultfloat << setprecision(4) << 1234.56` | `1235` |
| width 5, filled with zeros | `cout << setw(5) << setfill('0') << 42` | `00042` |
| left-aligned | `cout << left << setw(6) << "ab" << '|'` | `ab    |` |
| hexadecimal, octal | `cout << hex << 255 << ' ' << oct << 8` | `ff 10` |
| binary | `cout << bitset<8>(5)` | `00000101` |
| yes or no as words | `cout << boolalpha << true` | `true` |

`setw` holds only for the **next** output. `fixed`, `setprecision`, `setfill`, `hex` and `left` stay until they are changed.

**With `printf`:** `%d` for `int`, `%lld` for `long long`, `%u` and `%llu` without a sign, `%.10f` for `double`, `%s` for `s.c_str()`, `%c`, `%05d` for zeros in front, `%-6d` left-aligned, `%x` hexadecimal, `%%` for the percent sign. A wrong letter is undefined behaviour. `-Wall` warns.

**With `std::format`** (C++20, `<format>`): `format("{:.3f} {:>5} {:05d} {:b}", 2.0/3, 7, 42, 5)` gives `0.667     7 00042 101`. The type is found automatically. Alignment: `<` left, `>` right, `^` centred, with a fill character in front: `{:*^7}` turns `ab` into `**ab***`. Whether the judge's compiler knows `<format>` must be tested; g++ has had it since version 13.

### Worked example: time as HH:MM:SS

3,725 seconds. `h = 3725/3600 = 1`, `m = 3725 % 3600 / 60 = 125/60 = 2`, `s = 3725 % 60 = 5`.

`cout << setfill('0') << setw(2) << h << ':' << setw(2) << m << ':' << setw(2) << s;` prints `01:02:05`. `setw(2)` must be repeated, `setfill` not.

### Speed

- `'\n'` in place of `endl`: `endl` empties the buffer each time. With 10^6 lines, this makes a clear difference.
- With 10^6 numbers and more: the fast line at the top is needed, or an own reader.
- After `sync_with_stdio(false)`, do not mix `cin` with `scanf`, or `cout` with `printf`.
- **Interactive problems** are the exception: there you must flush after each question ([[ADH-13]]).

> [!watch] Spaces and line ends
> Most judges ignore spaces at the end of a line. A few do not. Print separators **between** elements: `cout << a[i] << " \n"[i + 1 == n];`

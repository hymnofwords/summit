---
id: LNG-02.01
title: "The template file and bits/stdc++.h"
level: L0
hard: false
prereqs: ["LNG-01.04"]
cues: ["contest template", "c++ template for competitive programming", "what is bits/stdc++.h", "#include <bits/stdc++.h>", "is bits/stdc++.h slow", "bits/stdc++.h not found", "using namespace std", "why using namespace std is bad", "reference to count is ambiguous", "reference to max is ambiguous", "global variable name clash", "using ll = long long", "typedef long long ll", "was not declared in this scope sort", "template compile warnings", "what to put in a template"]
---
> [!story] Minute one of a contest
> The contest starts. You open a blank file and begin typing: `#include <iostream>`, `#include <vector>`, `using namespace std;`, `int main()`. Two minutes later the first solution is written. You compile, and the compiler stops you:
>
> {{trace: LNG-02/nosort.diag.md}}
>
> The function `sort` lives in a header called `<algorithm>`, and you forgot to include it. The fix takes ten seconds, but you lost your focus, and the same thing will happen again with `<map>`, `<cmath>` or `<numeric>`. Meanwhile someone else has already submitted problem A, because they started from a file they prepared before the contest.
>
> That file is called a **template**. The Ladder asks you to make yours on day 5: "Make your contest template file (`#include <bits/stdc++.h>`, fast input/output, main)". This section explains the template line by line. The next sections go deeper into its two busiest parts: the fast input and output line ([[LNG-02.02]]) and the layout of `main` ([[LNG-02.03]]).

### The picture: headed notepaper

> [!picture] A pad of headed notepaper on your desk
> A small business does not write its name, address and phone number at the top of every letter by hand. It has the heading printed once, carefully, on a whole pad of paper. To write a letter, you tear off a fresh sheet and write only the message. Every letter looks right, and no letter ever goes out with the phone number missing.
>
> | Headed notepaper | Your contest template |
> |---|---|
> | Designing the heading once, at the print shop | Writing `template.cpp` once, at home, and testing it |
> | The pad of headed sheets on your desk | The file `template.cpp` in your contest folder |
> | Tearing off a fresh sheet for each letter | Copying the template into `A.cpp`, `B.cpp`, … for each problem |
> | The printed heading: name, address, phone | The fixed lines: `#include`, `using namespace std;`, the fast I/O line, `main` |
> | The blank space below the heading | The inside of `solve()`, where today's solution goes |
> | A typo in the heading, repeated on 500 sheets | A bug in the template, copied into every solution you write |
> | A heading so big it leaves no room for the letter | A template so long you cannot find your own code in it |
>
> The picture has limits, listed under "Where the picture breaks" near the end of this section.

### The idea in plain words

A template is a short file with the lines every solution needs. You write it once, compile it clean, and start every problem by copying it. Then the first thing you type in a contest is the solution itself, not the same five lines you have typed a hundred times.

A good template is **short**. Every line in it must earn its place, and you must know what each line does. That is what the rest of this section is about.

### Learn's template

Here is the whole template that Learn uses. Every program in Learn from now on starts from it.

{{code: LNG-02/template.cpp region=template}}

![template.cpp has fixed lines and an empty solve. A.cpp and B.cpp are copies in which only the inside of solve is new.](img/template.svg)

It has five parts. Here is what each one does, in one sentence each, and where Learn explains it in full:

| Line or lines | What it does | Explained in |
|---|---|---|
| `#include <bits/stdc++.h>` | Brings in the whole C++ standard library at once | This section |
| `using namespace std;` | Lets you write `cout` instead of `std::cout` | This section |
| `using ll = long long;` | Gives the big-number type `long long` the short name `ll` | This section and [[LNG-02.06]] |
| `void solve() { … }` | A function that handles one test case | [[LNG-02.03]] |
| `ios::sync_with_stdio(false);` and `cin.tie(nullptr);` | Make reading and printing much faster | [[LNG-02.02]] |
| `int t = 1; cin >> t; while (t--) solve();` | Runs `solve` once per test case | [[LNG-02.03]] |

You do not need to understand C++ yet to use the template. The C++ articles (LNG-03 onwards) teach each piece properly. What you need now is to know what the lines are for, so that you can trust them, and so that you know which ones to change.

### Line 1: `#include <bits/stdc++.h>`

C++ is the most popular language in contests, and one reason is its standard library, which already holds many data structures and algorithms [[book:CPH:13|(p. 3)]]. As [[LNG-01.01]] showed, a line starting with `#include` asks the preprocessor to paste a whole file into your program before compiling. The C++ standard library is split into many such files, called **headers**: `<iostream>` for `cin` and `cout`, `<vector>` for lists that can grow, `<algorithm>` for `sort`, `<map>`, `<set>`, `<cmath>`, `<string>`, and dozens more.

`bits/stdc++.h` is a header that does nothing but include all the others. On this computer it is a file of 150 `#include` lines, starting with `<cassert>`, `<cctype>`, `<cfloat>` and `<climits>`. One line in your program brings in the whole library, so an error like the one in the story above cannot happen.

Laaksonen opens both of his books with this exact line and calls it a feature of the g++ compiler [[book:CPH:14|(p. 4)]] · [[book:GCP:26|(p. 9)]]. That last part matters:

- `bits/stdc++.h` is **not part of standard C++**. It belongs to the library that comes with GNU g++.
- Microsoft's compiler (MSVC) does not have it. Apple's Clang, which runs when you type `g++` on a Mac, does not have it either ([[LNG-01.02]] shows how to install the real g++ there).
- The judges you will use offer GNU g++, so the line works on all of them. In a job, at school, or in code you share with other people, write the separate `#include` lines instead.

#### What it costs

Including 150 headers is not free. The compiler has to read all of them every time. Here is the same tiny program (read two numbers, print their sum), compiled with the release line on this computer, once with `<iostream>` and once with `<bits/stdc++.h>`:

| Measurement | With `<iostream>` | With `<bits/stdc++.h>` |
|---|---|---|
| Lines after the preprocessor | 42,540 | 168,220 |
| Release compile time (three runs) | 0.40–0.42 s | 1.43–1.45 s |
| Size of the finished program | 137,941 bytes | 137,941 bytes |

So the cost is about one extra second **per compile**, and nothing else. The finished program is exactly the same size, byte for byte, because only the parts of the library that you actually use end up inside it. Your program does not run any slower.

One second per compile is fine. In a two-hour contest you might compile thirty times, so it costs you half a minute in total. The checking build of [[LNG-01.05]] took 1.8 seconds for the template. If the waiting ever bothers you, a precompiled header cuts it to about 0.6 seconds. That trick is in [[LNG-02.05]], because it is part of tuning your own setup, not something you need on day 5.

### Line 2: `using namespace std;`

Everything in the standard library has a family name, `std`, short for "standard". The full name of `cout` is `std::cout`, the full name of `sort` is `std::sort`, and so on. The family is called a **namespace**.

The line `using namespace std;` says "when I write a name, also look in the `std` family". After it you can write `cout`, `vector` and `sort` without the `std::` in front. Both of Laaksonen's books explain it the same way [[book:CPH:14|(p. 4)]].

That is a big saving in a contest, and every competitive programmer does it. But it has one real danger, and it catches beginners in their first week.

#### Example: a global variable called `count`

Here is a program that keeps a counter in a variable declared outside `main`. Such a variable is called **global**: every part of the program can see it.

{{code: LNG-02/clash.cpp region=clash}}

Here is everything g++ printed:

{{trace: LNG-02/clash.diag.md}}

That is a lot of text for one short program, so here is how to read it. Start at the first line that says `error:`. It says `clash.cpp:8:5: error: reference to 'count' is ambiguous`. "Ambiguous" means "it could mean more than one thing". The `note:` lines below it list the candidates: two functions called `std::count` from the library (they count how often a value appears in a list), and your own `int count` on line 5. The second `error:` is the same problem again on line 9. (The line numbers count a comment line at the top of the file that is hidden here.)

What happened: `<bits/stdc++.h>` brought in a function named `count`, and `using namespace std;` made it visible by its short name. Now there are two things called `count` at the same level, and the compiler refuses to guess which one you mean.

The same program with the variable declared **inside** `main` compiles and runs fine:

{{code: LNG-02/clash-local.cpp region=local}}

{{trace: LNG-02/clash-local.run.md}}

A variable declared inside a function is called **local**. A local name hides any outer name that is spelled the same, so the compiler knows exactly which one you mean.

#### Which names are dangerous

This computer tried a global `int` with many common names, each in the program above. These gave the "ambiguous" error:

`count`, `next`, `prev`, `left`, `right`, `distance`, `data`, `size`, `rank`, `hash`, `max`, `min`, `begin`, `end`, `swap`, `find`, `move`

These compiled and printed 1: `sum`, `ans`, `total`, `cnt`, `res`, `index`, `y1`.

You do not need to memorise the lists. Remember the pattern: **many short English words are already names in the standard library**. When you see "reference to 'something' is ambiguous", rename your global variable (`cnt` instead of `count`, `nxt` instead of `next`), or move it inside a function. Two other fixes also worked here: deleting `using namespace std;` (then you must write `std::cout`), or writing `::count` to say "the global one, not the library's". Renaming is the simplest.

### Line 3: `using ll = long long;`

A normal whole number in C++ (`int`) only goes up to about 2 billion. Contest answers are often bigger, and then you need `long long`, which goes up to about 9·10^18. The types article (LNG-04) explains these limits in detail.

You will write `long long` dozens of times per contest, so the template gives it a short name. After `using ll = long long;`, writing `ll` means exactly the same as writing `long long`. The books spell this line in an older way, `typedef long long ll;` [[book:CPH:18|(p. 8)]]. Both do the same job. Section [[LNG-02.06]] compares them and the other shortcuts people put in templates.

### The rest: `solve`, the fast I/O line and the test-case loop

The remaining lines are explained in their own sections, because each has its own traps:
- The two lines that start `main` make reading and printing about twenty times faster, and they come with two rules you must not break. See [[LNG-02.02]].
- `solve()` holds one test case, and the loop at the end of `main` calls it once per test case. If the input has only one test case, you delete one line. See [[LNG-02.03]].

One more detail: `main` has no `return 0;` at the end. In C++, `main` is special. Reaching its closing brace counts as returning 0, which tells the judge "the program ended normally" ([[LNG-01.01]]). You may write `return 0;` if you like, but you do not need to.

### Compiling the template clean

The Ladder's practice task for day 5 is "Compile your template with no errors or warnings". Here is Learn's template compiled with the release line of [[LNG-01.04]], plus `-Werror`, which turns any warning into an error so that nothing can slip past:

```output
$ g++ -std=c++20 -O2 -Wall -Wextra -Wshadow -Werror template.cpp -o template
```

{{trace: LNG-02/template-release.diag.md}}

And with the checking line of [[LNG-01.05]], again plus `-Werror`:

```output
$ g++ -std=c++20 -O1 -g -Wall -Wextra -Wshadow -Werror -D_GLIBCXX_DEBUG -D_GLIBCXX_DEBUG_PEDANTIC -fsanitize=undefined -fsanitize-undefined-trap-on-error template.cpp -o template
```

{{trace: LNG-02/template-checking.diag.md}}

No output at all means no errors and no warnings. Do this test every time you change your template. A template that prints even one warning trains you to ignore warnings, and then you miss the one that matters.

When you run the compiled template, it reads one number, the number of test cases, and then calls the empty `solve` that many times. It prints nothing, which is correct for a solution that does nothing yet.

> [!pause] Quick check
> Your friend's program starts with `#include <iostream>` and `#include <vector>` only. It calls `sort`, and g++ says "'sort' was not declared in this scope". Name two different fixes.
>
> <details class="answer">
> <summary>Where does sort live?</summary>
>
> Add `#include <algorithm>`, the header where `sort` lives. Or replace the include lines with `#include <bits/stdc++.h>`, which brings in every header, `<algorithm>` included.
>
> </details>

### What goes in a template, and what stays out

People share huge templates online, some of them hundreds of lines long. Learn's rule is the opposite: **put a line in your template only if almost every solution needs it**. Everything else goes into separate files that you copy only when a problem needs them (the snippet folder of [[LNG-02.05]]).

Things that must **not** be in a template:
- **Prompts or labels.** `cout << "Enter n: ";` breaks every solution, because the judge reads every character you print ([[CON-01.03]]). The A01 module says the same thing: the program prints only the answer.
- **Debugging output** left switched on. Section [[LNG-02.06]] shows a safe way to keep debugging lines that only run at home.
- **Code you do not understand.** If a line in your template is a mystery to you, you cannot fix it when it breaks.
- **Long blocks of shortcuts** (macros). Section [[LNG-02.06]] shows real bugs they cause and which few are worth keeping.
- **File input lines** such as `freopen("input.txt", "r", stdin);` [[book:CPH:16|(p. 6)]]. Add them only for a contest that tells you to read from a file, as [[CON-01.03]] explains. Left in by mistake, the program reads from a file that does not exist on the judge.

A useful test: you should be able to type your whole template from memory in under a minute. Some contests, such as olympiads, do not let you bring any files, so you will have to (see [[LNG-02.05]]).

> [!booknote] Templates in the books
> Laaksonen's template is only the first three lines plus an empty `main`, compiled with `-std=c++11 -O2 -Wall` [[book:CPH:14|(p. 4)]] · [[book:GCP:26|(p. 9)]]. Learn compiles with C++20 and more warnings, as set up in [[LNG-01.04]]. Sannemo's template adds four shortcut macros (`rep`, `trav`, `all`, `sz`) and three short type names (`ll`, `pii`, `vi`) [[book:PAPS:61|(p. 49)]], because his book uses them in its code. Learn's template adds `ll`, the fast I/O line and the `solve` loop, and leaves the macros out. Section [[LNG-02.06]] explains each macro you will meet in books, so you can read their code.

> [!why] Why a template helps
> Contest programs are short, usually a few hundred lines at most, and nobody maintains them after the contest [[book:CPH:13|(p. 3)]]. What matters is writing them quickly and correctly. Under time pressure, every decision you have to make costs attention. A template moves the boring decisions (which headers, which I/O style, where the test-case loop goes) to a calm moment before the contest. You make them once, test them once, and then never think about them again.
>
> It also removes a whole class of mistakes. Every solution starts from a file that is known to compile without warnings in both builds. If something goes wrong, it is in the part you wrote today, which is much smaller and easier to search.

### Where the picture breaks

- A printed heading is only decoration: the letter means the same without it. The lines of a template **change how your program behaves**. The fast I/O line changes the rules for printing ([[LNG-02.02]]), and `using namespace std;` brings in names that can clash with yours.
- Reading a heading costs nothing. The compiler pays for `bits/stdc++.h` on **every compile**, about one second each time on this computer.
- A letterhead looks the same on every desk. `bits/stdc++.h` works only with GNU g++: on a Mac with Apple's Clang, or with Microsoft's compiler, the template does not compile at all.
- You never need to change a letterhead for a particular letter. You do change the template for some problems: deleting `cin >> t;` when the input holds a single test case ([[LNG-02.03]]).

### Mistakes and misconceptions

> [!watch] Naming a global variable `count`, `max`, `next` or `size`
> With `using namespace std;`, these names already belong to the library, and g++ says "reference to 'count' is ambiguous". Use another name, such as `cnt`, `mx` or `nxt`, or declare the variable inside the function that uses it.

> [!watch] Thinking `bits/stdc++.h` makes the program slow
> It makes **compiling** about one second slower. The finished program was the same size to the byte, and it runs at the same speed. There is no reason to avoid it in contests.

> [!watch] Using `bits/stdc++.h` outside g++
> On a Mac (Apple Clang) or in Visual Studio (MSVC), the file does not exist and the template fails with "file not found". Install GNU g++ as shown in [[LNG-01.02]], or write the individual `#include` lines.

> [!watch] Copying a huge template from someone else
> A 200-line template full of shortcuts you do not understand will one day break in a way you cannot fix during a contest. Start with Learn's short template, and add a line only after you have needed it several times.

> [!watch] Leaving a prompt or a debug line in the template
> One stray `cout << "Enter n: ";` turns every solution into Wrong answer, and you will not see why, because your answers look right on screen. Keep the template free of any output.

> [!watch] Editing the template and not recompiling it
> A typo added to `template.cpp` on Monday shows up as a strange error in every problem on Tuesday. After any change, compile the template alone in both builds and check that nothing is printed.

> [!watch] Treating the template as standard C++
> `bits/stdc++.h` and `using namespace std;` are contest habits. Code for school, a job or an open-source project uses the separate headers and usually writes `std::` in full. Know which world you are writing for.

### Check yourself

**1. What does** `#include <bits/stdc++.h>` **do, and which compiler provides it?**

<details class="answer">
<summary>What does one line replace?</summary>

It includes every header of the C++ standard library at once, so you never have to remember which header holds `sort`, `map` or `sqrt`. It belongs to the library of GNU g++; it is not part of standard C++, and Microsoft's compiler and Apple's Clang do not have it.

</details>

**2. True or false: a program that includes** `bits/stdc++.h` **runs slower than the same program with only the headers it needs. Give a reason.**

<details class="answer">
<summary>Compile time or run time?</summary>

False. Only compiling is slower, about one second more per compile on this computer, because the compiler reads 168,220 lines instead of 42,540. The finished program was exactly the same size (137,941 bytes) in both cases, because only the parts of the library you use end up inside it.

</details>

**3. Predict what g++ says about this program, and give two ways to fix it.**

{{code: LNG-02/next.cpp region=next}}

<details class="answer">
<summary>Who else owns that name?</summary>

The real compile said `next.cpp:8:13: error: reference to 'next' is ambiguous`. The library has a function called `std::next`, and `using namespace std;` makes it visible as `next`, so there are two things with that name. Fixes: rename the global variable (for example `nxt`), or move it inside `main`, where a local name hides the library's one. Removing `using namespace std;` or writing `::next` also works.

</details>

**4. Which of these belong in a contest template: (a)** `#include <bits/stdc++.h>`**, (b)** `cout << "Enter the number of test cases: ";`**, (c) the fast I/O line, (d) a 40-line segment tree, (e)** `using ll = long long;`**?**

<details class="answer">
<summary>Which lines does every solution need?</summary>

For the GNU C++ setup used here, keep (a), (c) and (e) as conveniences. The header in (a) is specific to some toolchains. Omit (b) because an unsolicited prompt adds output tokens the judge did not request. Keep (d) in the snippet folder ([[LNG-02.05]]) until a problem needs a segment tree.

</details>

**5. You changed your template and now every new solution prints a warning about an unused variable. Why is this worth fixing at once, even though the programs still work?**

<details class="answer">
<summary>What do you stop reading?</summary>

With `-Werror` the warning stops the compile, so nothing works until it is fixed. Without it, a warning that appears in every program teaches you to stop reading warnings, and then you miss a real one, such as an uninitialised variable, in the code you wrote today. A template must compile with no output at all in both builds.

</details>

**6. Explain it back: in three sentences, why do competitive programmers use a template?**

<details class="answer">
<summary>Decide once, calmly</summary>

A template holds the lines every solution needs, written and tested once before the contest. Starting each problem from it saves typing and removes small mistakes such as a forgotten header, so your attention goes to the actual problem. Because the template is known to compile clean, any error you see comes from the code you wrote today.

</details>

### Change one thing

Take the program with the global `count` and replace `#include <bits/stdc++.h>` by `#include <iostream>`. Keep `using namespace std;` and everything else. Does the clash go away?

On this computer it did: the program compiled and printed 1. `<iostream>` alone did not bring in the library's `count`. Then one more line was added, `#include <algorithm>`, and the error came back.

So the same variable name is fine or broken depending on which headers happen to be included. That is a fragile thing to rely on. With the template you always have every header, and the rule stays the same in every program: no short English word as a global name.

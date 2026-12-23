---
id: LNG-01.02
title: "Installing the tools"
level: L0
hard: false
prereqs: ["LNG-01.01"]
cues: ["how to install g++ on windows", "msys2 setup", "mingw", "wsl", "install g++ ubuntu", "g++ on mac", "g++ is not recognized", "add to PATH", "vs code c++ setup", "code runner", "which compiler should I use", "check g++ version", "bits/stdc++.h not found on mac", "contest computer editor"]
---
> [!story] Day 1, first command
> Ladder day 1 says: install a C++ compiler and an editor, then compile Hello World from the terminal. You download something called MSYS2, click through an installer, open a terminal, and type the command from the Ladder.
>
> The terminal answers: `'g++' is not recognized as an internal or external command, operable program or batch file.`
>
> You installed it. You saw the files appear. So why can the terminal not find it? The compiler is on your disk, but the terminal does not know where to look. This section installs the tools on Windows, Linux and macOS, explains that message, and ends with a check that proves everything works.

### The picture: the contacts list on your phone

> [!picture] A phone can only call names that are in its contacts list
> When you say "call Mum" to your phone, it does not search the whole world. It looks through its contacts list, from the top, and calls the first entry called Mum. If there is no Mum in the list, it says it does not know that name, even if Mum is standing next to you. You can always type the full number instead, and that works without any contact at all.
>
> | The phone | The terminal |
> |---|---|
> | Saying a name: "call Mum" | Typing a program's name: `g++` |
> | The contacts list | The **PATH**: a list of folders the terminal searches for programs |
> | Finding the name and calling | Finding `g++.exe` in one of those folders and running it |
> | "I don't know anyone called Mum" | `'g++' is not recognized …` |
> | Dialling the full number | Typing the full path: `C:\msys64\ucrt64\bin\g++.exe` |
> | Two contacts both called Mum: the phone calls the first | Two compilers on the PATH: the first folder in the list wins |
> | Adding a contact on your laptop does not change your phone | Changing the PATH in Settings does not change a terminal that is already open |
>
> The picture has limits. They are listed under "Where the picture breaks", further down.

### The idea in plain words

Setting up has three parts. Install a **compiler** (g++ is the one Learn uses, and the one most judges use). Make sure the **terminal can find it**, which on Windows means adding its folder to the PATH. Install an **editor**, a program for writing code, which can be as fancy as Visual Studio Code or as plain as Notepad. Then prove it works by compiling and running a test program.

Sannemo warns in *Principles of Algorithmic Problem Solving* that install instructions "rot": websites move and menus change names [[book:PAPS:30|(p. 18)]]. The steps below were right in December 2026. If a button has moved, the idea behind each step stays the same, and the check at the end tells you when you are done.

### Windows: MSYS2 and its g++

Windows comes with no C or C++ compiler, as *Modern C* points out [[book:MC:17|(p. 5 printed)]]. Sannemo recommends a MinGW-w64 build of g++, which is g++ made for Windows [[book:PAPS:30|(p. 18)]]. The easiest way to get a current one is **MSYS2**, the route the Ladder suggests on day 1, and the one this computer uses.

1. **Download and run the installer** from msys2.org. Keep the suggested folder, `C:\msys64`. A folder with no spaces in its name avoids trouble later.
2. **Open the MSYS2 UCRT64 terminal** from the Start menu. MSYS2 comes with several terminals: UCRT64, MINGW64, CLANG64, MSYS and others. They install different versions of every tool. Use **UCRT64**, the one recommended for new Windows programs.
3. **Install the compiler** by typing this command and pressing Enter, then Enter again to accept:

```text
pacman -S mingw-w64-ucrt-x86_64-gcc
```

`pacman` is MSYS2's package manager, the program that downloads and installs software. On this computer the installed package reports itself as `mingw-w64-ucrt-x86_64-gcc 15.2.0-13`, with a size of 245 MB.

4. **Add the compiler's folder to the PATH.** The compiler now lives in `C:\msys64\ucrt64\bin`. Open the Start menu, search for "environment variables", and choose "Edit environment variables for your account". Select the variable called `Path`, press Edit, then New, and paste `C:\msys64\ucrt64\bin`. Press OK on every window.
5. **Close every terminal and open a new one.** A terminal reads the PATH once, when it starts. Terminals that were already open keep the old list.

**The second route: WSL.** Windows can also run a real Linux system inside it, called the Windows Subsystem for Linux. You install it by running `wsl --install` in a PowerShell window opened as administrator, then you follow the Linux steps below inside the Ubuntu window it creates. WSL gives you exactly the tools of a Linux contest machine, including AddressSanitizer ([[LNG-01.05]]). The cost is a second operating system to look after, with its own files. This route was not checked on this computer; the MSYS2 route was.

### Linux and macOS

**Ubuntu and similar Linux systems.** The compiler is one command away [[book:PAPS:31|(p. 19)]]:

```text
sudo apt install g++
```

`sudo` runs the command as the administrator and asks for your password. Many people install `build-essential` instead, which brings g++ together with the other basic build tools. On Linux, `/usr/bin` is already on the PATH, so no further step is needed.

**macOS.** Apple's compiler comes with its developer tools. Sannemo suggests installing Xcode from the App Store [[book:PAPS:31|(p. 19)]]; a smaller download, the command-line tools alone, comes with the command `xcode-select --install`. Be aware of one surprise: on a Mac, the command `g++` runs Apple's **Clang** compiler under a different name. Clang is a fine compiler, but its library has no `bits/stdc++.h`, the one-line include that most contest templates use (the template article, LNG-02, explains it). If you want the real g++, the Homebrew package manager installs it with `brew install gcc`, under a name with the version number, such as `g++-15`. These macOS details were not checked on this computer.

### Checking that it works

#### Example: checking the install on this computer

Open a new terminal and ask the compiler for its version. This is a real session in Windows PowerShell on this computer (PowerShell's prompt is shown as `PS>`):

```output
PS> g++ --version | Select-Object -First 1
g++.exe (Rev13, Built by MSYS2 project) 15.2.0
PS> where.exe g++
C:\msys64\ucrt64\bin\g++.exe
```

The first command printed the compiler's name and version: g++ 15.2.0, built by MSYS2. (`| Select-Object -First 1` only keeps the first line of the answer; without it, three lines of copyright notice follow.) The second command asked Windows **where** the program it would run lives. In PowerShell type `where.exe`, with the `.exe`, because plain `where` means something else there. In the older cmd terminal, `where g++` works. In bash the same question is `which g++`:

```output
$ which g++
/c/msys64/ucrt64/bin/g++
$ g++ -dumpversion
15.2.0
```

Bash writes the same folder in its own style, `/c/...` instead of `C:\...`.

Then check that the compiler knows C++20, the version Learn uses. This tiny program uses `contains`, a feature added in C++20:

{{code: LNG-01/contains.cpp}}

Compiled with `g++ -std=c++20 -O2 -Wall -Wextra -Wshadow`, it printed:

{{trace: LNG-01/contains.run.md}}

If your compiler is older than about 2020, the `-std=c++20` option may be unknown, or `contains` may be missing. Then install a newer version. The judge will have one.

Finally, compile and run Hello World from [[LNG-01.01]]. When it prints its line, you are set up.

#### Example: the "not recognized" message, and the fix

To see the message from the story on purpose, the PATH was cut down to the two Windows system folders, so the compiler's folder was missing. In PowerShell:

```output
PS> $env:PATH = "C:\Windows\System32;C:\Windows"; g++ --version
g++ : The term 'g++' is not recognized as the name of a cmdlet, function, script file, or operable program. Check the 
spelling of the name, or if a path was included, verify that the path is correct and try again.
```

(PowerShell added a few more lines pointing at the command; they say the same thing.) In cmd, with the same short PATH:

```output
C:\lng01ps> set PATH=C:\Windows\System32;C:\Windows
C:\lng01ps> g++ --version
'g++' is not recognized as an internal or external command,
operable program or batch file.
```

![The terminal tries each PATH folder from the top and runs the first g++.exe it finds, in C:\msys64\ucrt64\bin.](img/path-search.svg)

Both messages mean "no folder on my list holds a program called g++". The cure is to put the folder back at the front of the list:

```output
PS> $env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH; g++ --version | Select-Object -First 1
g++.exe (Rev13, Built by MSYS2 project) 15.2.0
```

A change made this way, by typing `$env:PATH = …`, lasts only until that terminal closes. The permanent fix is step 4 of the Windows install, followed by a fresh terminal.

> [!pause] Quick check
> You added `C:\msys64\ucrt64\bin` to the PATH in Settings, but the terminal you had open still says "not recognized". What do you do?
>
> <details class="answer">
> <summary>When does a terminal read the list?</summary>
>
> Close that terminal and open a new one. A terminal reads the PATH when it starts, so the old window still has the old list.
>
> </details>

### An editor

Any program that saves plain text can be used to write C++. An editor made for code adds colours, automatic indenting and a terminal in the same window, and that saves a lot of small effort.

**Visual Studio Code** is the editor Sannemo recommends and the one the Ladder names [[book:PAPS:30|(p. 18)]]. After installing it from code.visualstudio.com:
- Open the Extensions panel and install **C/C++** by Microsoft (its identifier is `ms-vscode.cpptools`). It adds colours, error underlining and help while you type.
- Open the built-in terminal with Ctrl+` (the key above Tab). This is where you compile and run, exactly as in the sessions in this article. You can choose which shell it uses, for example Git Bash or PowerShell, from the small arrow next to the plus sign.
- Sannemo also installs **Code Runner** (`formulahendry.code-runner`), which compiles and runs the current file with Ctrl+Alt+N, and turns on its settings "Run in Terminal" and "Save All Files Before Run" [[book:PAPS:31|(p. 19)]]. If you use it, open its command in the settings and add the options from [[LNG-01.04]] (`-std=c++20 -O2 -Wall -Wextra -Wshadow`), so the one-key run uses the same rules as the judge.

**Other editors** work too: Vim and Emacs (fast once learned, and present on almost every Linux machine), Geany, Code::Blocks (which can come with its own MinGW compiler), CLion, and Notepad++. Microsoft's Visual Studio is a different case: it brings its own compiler, MSVC, which has different options and no `bits/stdc++.h`. You can still use it as an editor and compile with g++ in a terminal.

### Contest computers

At home you choose your tools. At an onsite contest you get what is installed. Laaksonen's chapter on preparing for the IOI in *Guide to Competitive Programming* describes a typical contest computer: Linux, a few compilers, a few editors and some tools, and no guarantee that your favourite editor or its plug-ins are there [[book:GCP:332|(p. 325)]]. His advice:
- Be ready to use Vim, Emacs or a plain editor with no special features.
- Learn to compile and run on the command line, because a graphical interface may not be there. The next section ([[LNG-01.03]]) teaches exactly that.
- Read the contest's environment document before you travel. It lists the hardware, compilers and editors, and sometimes links a virtual machine image you can run at home to practise in the same set-up [[book:GCP:333|(p. 326)]].

That is a good reason to learn the terminal route now, even if you later use an editor's Run button every day.

> [!why] Why bother with the terminal and the PATH at all
> Editors with a Run button hide the compile command. That is comfortable until something goes wrong: the button uses an old compiler, or no warnings, or C++17 instead of C++20, and you cannot see why your program behaves differently from the judge's run.
>
> Setting up g++ on the PATH and compiling in a terminal puts every choice in front of you: which compiler, which version of C++, which warnings, which input file. It is also exactly how judges and contest machines work. Once that works, any editor can sit on top of it, and you know what its button does.

### When your own computer is not available

Some judges offer a custom run. If that option is available, paste the source and a small test input, then compare the result with your local run. This is especially useful when you suspect a compiler difference. Check which language version the page uses. If the judge has no custom run, use the sample files locally.

### Where the picture breaks

- A contact stores **one** number for one name. The PATH stores **folders**, and one folder can hold hundreds of programs. Adding `C:\msys64\ucrt64\bin` makes `g++`, `gcc`, `gdb` and many others findable at once.
- A phone's contacts are sorted by name. The PATH is searched **in the order you wrote it**. If an old compiler's folder comes first, its `g++` runs, and `where.exe g++` lists every match, first one first.
- Calling the wrong Mum is obvious after one word. Running the wrong compiler is not: both print nothing when the compile works. Only `g++ --version` tells you which one answered.
- Each terminal is like a **separate phone** that copied the contacts list when it was switched on. Changing the list in Settings reaches only the terminals opened afterwards.

### Mistakes and misconceptions

> [!watch] Forgetting to open a new terminal
> You add the folder to the PATH and try again in the same window. It still says "not recognized". Close every terminal, including the one inside your editor, and open a new one. Sometimes the editor itself must be restarted.

> [!watch] Two compilers on the PATH
> An old MinGW, a Code::Blocks compiler and MSYS2 can all be installed at once. The first folder in the PATH wins, and it may be the oldest. Run `where.exe g++` (or `which -a g++` in bash) to see every match, and `g++ --version` to see which one runs.

> [!watch] Installing g++ in the wrong MSYS2 environment
> Installing a `mingw-w64-x86_64-…` or plain `gcc` package puts a compiler in another folder (`mingw64\bin` or `usr\bin`), not in `ucrt64\bin`. Either add the matching folder to the PATH or, better, install the UCRT64 package named above and use that folder.

> [!watch] Spaces and unusual letters in folder names
> A folder like `C:\Program Files\My Compiler` or a user name with accented letters can confuse tools and scripts. Keep the compiler in `C:\msys64` and your contest work in a short folder such as `C:\cp`.

> [!watch] Expecting `bits/stdc++.h` on a Mac
> The `g++` command on macOS is Apple's Clang, whose library does not have it. Install GCC with Homebrew and use `g++-15` (or whatever version it installs), or write the individual `#include` lines.

> [!watch] Trusting the Run button without looking at its command
> An editor's Run button often compiles with no warnings and the compiler's default C++ version, which was C++17 on this computer. Check its settings and add `-std=c++20 -O2 -Wall -Wextra -Wshadow`, or compile in the terminal yourself.

> [!watch] Copying old install guides word for word
> Many guides online point at MinGW builds that stopped being updated years ago, with compilers too old for C++20. Use the C++20 test above on whatever you install: if it does not print 31, look for a newer compiler.

### Check yourself

**1. What does the PATH hold, and what does the terminal do with it when you type** `g++`**?**

<details class="answer">
<summary>A list of folders</summary>

The PATH holds a list of folders. When you type `g++`, the terminal looks in those folders in order and runs the first program called g++ (on Windows, `g++.exe`) that it finds. If none of the folders holds one, it reports that the command is not recognized.

</details>

**2. True or false, with a reason: if** `where.exe g++` **prints two lines, the second compiler is the one that runs.**

<details class="answer">
<summary>Read the list from the top</summary>

False. `where.exe` lists the matches in PATH order, and the terminal runs the first one. If the first line is an old compiler, move the folder you want to the front of the PATH, or remove the old one.

</details>

**3. Your friend on a Mac compiles a program that starts with** `#include <bits/stdc++.h>`**, and** `g++` **says the file is not found. The same file compiles on Codeforces. Why?**

<details class="answer">
<summary>Ask which compiler really answered</summary>

On macOS the `g++` command runs Apple's Clang compiler, and its standard library does not include `bits/stdc++.h`. Codeforces uses the GNU g++ compiler, which has it. Installing GNU GCC on the Mac (for example with Homebrew) or listing the individual headers fixes it.

</details>

**4. You typed** `$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH` **in PowerShell and g++ works. The next morning, in a new window, it is "not recognized" again. What happened?**

<details class="answer">
<summary>How long does that change live?</summary>

Setting `$env:PATH` in a terminal changes only that terminal, and only until it closes. For a permanent change, edit the `Path` variable in "Edit environment variables for your account" and open a new terminal.

</details>

**5. Which check tells you that your compiler supports the version of C++ Learn uses, and what should you see?**

<details class="answer">
<summary>Look for the number the test prints</summary>

Compile the `contains` test program with `-std=c++20` and run it. It should compile without errors and print 31. An old compiler either rejects `-std=c++20` or reports that `std::map` has no member called `contains`.

</details>

**6. Explain it back: in three sentences, why does Learn want you to be able to compile from a terminal even if you use an editor with a Run button?**

<details class="answer">
<summary>What does a Run button hide?</summary>

The terminal shows every choice the Run button hides: which compiler runs, which C++ version and which warnings are on. Judges and onsite contest computers work this way, often with no graphical editor at all. Once the terminal route works, any editor can be put on top of it and you know exactly what its button does.

</details>

### Change one thing

Your PATH lists `C:\old-mingw\bin` first and `C:\msys64\ucrt64\bin` second. Both folders hold a `g++.exe`, and the first is ten years old. You type `g++ --version`. Which one answers? The old one, because the search stops at the first match.

Now swap the two lines in Settings and open a new terminal. Nothing was installed and nothing was deleted, and the same command gives a different compiler. So when a feature "does not exist", do not reinstall anything yet. Run `where.exe g++`, read the first line, and you know which compiler you are talking to.

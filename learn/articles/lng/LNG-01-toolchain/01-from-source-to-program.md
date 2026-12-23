---
id: LNG-01.01
title: "From source code to a running program"
level: L0
hard: false
prereqs: ["CON-01.01"]
cues: ["what is a compiler", "how do I run a cpp file", "double-clicking my program does nothing", "what is an exe", "compiled versus interpreted", "what does g++ do", "what is the C++ standard", "c++17 c++20 c++23", "what does return 0 mean", "exit code", "import std", "hello world c++"]
---
> [!story] The file that would not run
> You type your first C++ program into a text editor, exactly as a book shows it, and save it as `hello.cpp`. Then you double-click the file, expecting the words "Hello, World!" to appear.
>
> Instead, the file opens again in the editor. Nothing runs. You try a different program to open it with, and you get the same text back, letter for letter.
>
> Nothing is broken. A `.cpp` file is a text file, like a letter or a shopping list. Your computer cannot follow C++ directly. Something has to turn the text into instructions the processor understands, and only that new file can run. That something is the **compiler**, and this section is about what it does.

### The picture: a recipe book translated once

> [!picture] Translating a recipe book for a cook who reads only one language
> Imagine you write a recipe book in English. Your cook reads only Japanese. You hire a translator. The translator reads the whole book first, then hands back a complete Japanese copy. From then on the cook works from the translation, as many times as you like, without the translator in the room.
>
> If a sentence in your English is broken, say a recipe step with no verb, the translator stops and tells you which page and line, before any cooking happens. If a sentence is grammatical but looks odd ("add 200 spoons of salt"), a good translator writes a note in the margin and translates it anyway.
>
> | The recipe book | Compiling a program |
> |---|---|
> | Your English text | The source code: the `.cpp` file you write |
> | The cook who reads only Japanese | The processor, which follows only machine code |
> | The translator | The compiler (here `g++`) |
> | The finished Japanese copy | The executable: `hello.exe` on Windows, `hello` on Linux and macOS |
> | Cooking from the copy many times | Running the program again and again without compiling again |
> | "Page 3, line 5 has no verb, I cannot translate it" | A compile error, with the file name, line and column |
> | A note in the margin: "200 spoons? Did you mean 2?" | A warning: the program still compiles, but something looks wrong |
> | A cook in France needs a French copy | A Windows executable does not run on a Mac; you compile again there |
> | Changing a recipe means a new translation | Editing the source means compiling again before the change takes effect |
>
> The picture has limits. They are listed under "Where the picture breaks", further down.

### The idea in plain words

You write a program as text, in a language people can read. The processor inside your computer understands only **machine code**: long lists of tiny numeric instructions. A **compiler** is a program that reads your text, checks that it follows the rules of C++, and writes a new file of machine code called an **executable**. You run the executable, not the text.

For these contest programs, first **compile** the source into an executable, then **run** that executable. Recompile after changing the source. The judge in [[CON-01.01]] builds your submission in its own environment and may stop testing as soon as one case fails.

### What the compiler actually does

When you type one command, `g++ hello.cpp -o hello`, several programs run one after another. You rarely need to think about them separately, but knowing the steps explains some strange messages later. Gustedt's *Modern C* notes that the tool is called a compiler even though "translator" would be more accurate, because the work happens in several steps [[book:MC:16|(p. 4 printed)]].

1. **The preprocessor** handles every line that starts with `#`. The line `#include <iostream>` means "paste the whole file called iostream here". That file pastes in other files, and so on. Hello World is 5 lines long; after the preprocessor it was 42,543 lines on this computer. A program with no `#include` at all grew from 1 line to 5.
2. **The compiler proper** checks the grammar and the types, and translates the C++ into machine instructions. This is the step that reports most errors and warnings.
3. **The assembler** packs those instructions into an **object file**, a file of machine code that is not yet a complete program. For Hello World the object file was 1,164 bytes.
4. **The linker** joins your object file with the ready-made machine code of the standard library (the code that really prints text, for example) and with the start-up code every program needs. The result is the executable. For Hello World it was 137,236 bytes.

![One g++ command turns 5 lines of text into 42,543 expanded lines, an object file, and an executable of 137,236 bytes.](img/steps.svg)

Stroustrup's *A Tour of C++* describes the same route: source files go to the compiler, object files go to the linker, and the linker produces the executable [[book:TOUR:ch01.xhtml|§1.2]]. Big programs are split into many source files, each compiled separately and linked at the end. Contest programs are always one file, so for you it is one command.

> [!pause] Quick check
> Which step turns `#include <iostream>` into thousands of lines?
>
> <details class="answer">
> <summary>Look at the lines that start with #</summary>
>
> The preprocessor. It replaces the `#include` line with the full text of the iostream file and of every file that one includes in turn.
>
> </details>

### Example: Hello World, from text file to running program

Here is the program. You do not need to understand the lines yet; the output and input article (LNG-03) explains each one. Type it into a file called `hello.cpp`.

{{code: LNG-01/hello.cpp region=hello}}

This is a real terminal session on this computer (Windows 11, with the g++ compiler from MSYS2, in the bash terminal that MSYS2 and Git provide). The lines starting with `$` are what was typed; the other lines are what the computer printed. The terminal itself is the subject of [[LNG-01.03]]; for now, read it as a conversation.

```output
$ ls
hello.cpp
minimal.cpp
return3.cpp
$ g++ hello.cpp -o hello
$ ls
hello.cpp
hello.exe
minimal.cpp
return3.cpp
$ ./hello
Hello, World!
```

Follow what happened, line by line:
- `ls` listed the files in the folder: three source files and nothing else.
- `g++ hello.cpp -o hello` asked the compiler to read `hello.cpp` and write the executable under the name `hello` (`-o` means "output file"). It printed nothing, and on the command line no news is good news: the compile worked.
- The second `ls` shows a new file, `hello.exe`. On Windows, g++ adds `.exe` by itself.
- `./hello` ran the executable. The `./` means "the program in this folder"; [[LNG-01.03]] explains why it is needed. The program printed its one line and finished.

Ladder day 1 asks you to do exactly this and then change the program to print your name. Do it now if you have a compiler; if not, [[LNG-01.02]] installs one. Sannemo's advice in *Principles of Algorithmic Problem Solving* is worth repeating: type every example yourself and run it, because reading code is not the same as knowing it [[book:PAPS:29|(p. 17)]].

### Compiled languages and interpreted languages

C and C++ are **compiled** languages: the whole program is translated before it runs. Gustedt's first takeaway in *Modern C* is exactly this sentence for C [[book:MC:16|(p. 4 printed)]].

Some languages, such as Python, are usually **interpreted**. A program called an interpreter reads your source and carries out each step as it goes, every time you run it. In the recipe picture, an interpreter is a translator who stands next to the cook and translates each line out loud while the cook works.

Both ways work, and each has a price:
- A compiled program starts running at full speed, because the translation was done once, in advance. This is the main reason contest programmers use C++. It is also why the judge can give C++ the tightest time limits.
- A compiled program must be compiled again after every change, and again for every kind of computer. An interpreted program runs as soon as you save it.
- A compiler checks the whole program before anything runs. A typo in a rarely used branch is caught at once. An interpreter may only find it when that line is finally reached, perhaps on test 37.

### One program, many machines

Machine code is not the same everywhere. A phone's processor and a laptop's processor understand different instructions, and Windows, Linux and macOS each package executables differently. *Modern C* calls the result **platform dependent**: `hello.exe` built on this Windows computer will not run on a Mac or a phone [[book:MC:16|(p. 4 printed)]].

The source code is different. A correct C++ program can be compiled on any of those systems and should behave the same way. This is what programmers mean by **portable** code, and Stroustrup stresses that it is the source that is portable, not the executable [[book:TOUR:ch01.xhtml|§1.2]]. The judge does not need your executable. It takes your source and compiles it on its own machine, with whatever operating system that machine runs.

There is a catch that Gustedt points out: some compilers accept programs that break the rules, and some add extra features of their own. A program that works with one compiler is not proven correct everywhere [[book:MC:16|(p. 4 printed)]]. The warnings in [[LNG-01.04]] and the checking build in [[LNG-01.05]] are how you catch most of these problems at home.

### The C++ standard and its versions

C++ is defined by an international standard, a long document that says what every piece of the language means. A new version comes out every three years. The ones you will meet are C++98, C++11, C++14, C++17, C++20 and C++23. Each one adds features; very little is ever removed.

The standard describes two kinds of things [[book:TOUR:ch01.xhtml|§1.2]]:
- **The core language**: built-in types such as `int`, loops, conditions, functions.
- **The standard library** supplies tools such as `vector`, sorting and input and output. The contest toolchain provides the library headers and the compiled components they need.

You tell g++ which version to follow with the option `-std=`. Learn uses `-std=c++20`, the version the Ladder's module A01 asks for. If you leave the option out, g++ picks its own default. On this computer the default of g++ 15.2 was C++17 with some GNU extras: a program using a C++20 feature failed to compile until `-std=c++20` was added. [[LNG-01.04]] shows that error.

Here is one more C++ feature worth knowing about. C++23 lets you write `import std;` instead of the `#include` lines, and *A Tour of C++* uses it in its examples [[book:TOUR:ch01.xhtml|§1.2.1]]. Here is what g++ 15.2 said about it with the usual command:

{{code: LNG-01/import-std.cpp}}

{{trace: LNG-01/import-std.diag.md}}

In this run, the compiler requested `-fmodules`. With that option and a separate step to build the library module (2.4 seconds here), the program printed Hello, World! A judge may use a different compiler or omit that preparation. Use the standard `#include` headers for the examples here.

### The main function and the exit code

A standalone contest program defines one `main` function. The runtime can initialise global objects before calling it. Returning from `main` starts normal termination, which can include cleanup such as destroying global objects [[book:TOUR:ch01.xhtml|§1.2.1]].

The smallest legal C++ program is one line:

{{code: LNG-01/minimal.cpp region=minimal}}

It does nothing, and that is allowed. `int main()` says "here is the function called main, and it gives back a whole number". The braces `{ }` hold its body, which is empty here. Everything after `//` is a **comment**: a note for people, ignored by the compiler.

The whole number that `main` gives back is the program's **exit code**. It goes to whatever started the program: the terminal, a script, or the judge. By agreement, 0 means "everything went fine" and any other number means "something failed". If `main` ends without a `return` line, C++ counts it as `return 0`.

#### Example: three programs and their exit codes

Here are three small programs, each compiled and run by the Learn build script, which records what they printed and the exit code they gave back.

The minimal program prints nothing and reports success:

{{trace: LNG-01/minimal.run.md}}

Hello World prints its line and also reports success, because its `main` ends without a `return`:

{{trace: LNG-01/hello.run.md}}

This program prints a message and then reports failure on purpose:

{{code: LNG-01/return3.cpp region=return3}}

{{trace: LNG-01/return3.run.md}}

In the bash terminal you can see the exit code of the last program with `echo $?`:

```output
$ ./return3; echo $?
Something went wrong
3
```

Stroustrup notes that Linux and Unix tools use this number a lot and Windows programs rarely do [[book:TOUR:ch01.xhtml|§1.2.1]]. The judge always does. As [[CON-01.05]] showed, a non-zero exit code gives **Runtime error**, even when every printed number is right. So contest programs end with `return 0;` or with no `return` at all, never `return 1;`.

### Why compile at all

> [!why] Why the extra step is worth it
> Compiling looks like a chore: one more command between writing and running. It pays for itself in three ways.
>
> **Speed.** The translation is done once. When the program runs, the processor follows ready machine code with no translator in the way. The optimiser inside the compiler also rewrites your code into faster instructions; in [[LNG-01.04]] the same program ran in 1.4 seconds instead of 5.4 once optimisation was switched on.
>
> **Checks before running.** The compiler reads every line, including the ones your sample never reaches. Spelling mistakes, missing semicolons and many type mistakes are caught before the program runs even once. With warnings switched on, it also points at lines that are legal but probably wrong.
>
> **Match the judge’s build.** Select the same C++ language version and use similar compiler options locally. This catches many compatibility problems before submission. Differences in installed headers and compiler versions can still matter.

### Where the picture breaks

The translated recipe book is a good picture, but a real compiler differs from a translator in ways that matter.

- A translator keeps your steps in your order. A compiler with optimisation switched on may **rearrange, merge or delete** steps, as long as a correct program gives the same output. This is why a buggy program can behave differently with and without optimisation, as [[LNG-01.05]] shows.
- A translator might notice that a recipe tastes bad. A compiler **never checks your idea**. It checks grammar and types. A program that compiles perfectly can still compute the wrong answer, as many Wrong answer verdicts prove.
- A translator works from one book. The linker also **pulls in other books**: the standard library's machine code and start-up code. That is why Hello World's executable is over a hundred times bigger than its object file.
- A translation is readable by a person who knows Japanese. Machine code is not meant to be read by people at all.

### Mistakes and misconceptions

> [!watch] Running the old executable after editing the source
> You fix a bug, save the file, and run `./hello` again. The output has not changed. You forgot to compile again, so you ran the old executable. After every edit: save, compile, then run. [[LNG-01.04]] shows a way to compile and run with one command so the two cannot get out of step.

> [!watch] Double-clicking a console program
> On Windows, double-clicking `hello.exe` opens a window, runs the program, and closes the window the moment `main` ends, often too fast to see anything. Console programs are meant to be run from a terminal, where the output stays on the screen.

> [!watch] Saving the file as `hello.cpp.txt`
> Some editors add `.txt` without asking, and Windows hides known file endings by default. Then `g++ hello.cpp` says the file does not exist. Turn on "File name extensions" in the File Explorer's View menu, or check the name with `ls` in the terminal.

> [!watch] Thinking that "it compiles" means "it is correct"
> The compiler checks the rules of the language, not the rules of your problem. The `t = 0` bug in [[LNG-01.04]] compiles without a single message under the default options and prints the wrong answer.

> [!watch] Expecting your executable to run on another kind of computer
> Machine code depends on the processor and the operating system. To run your program on a Mac, compile the source on the Mac. This is also why judges ask for source code, not executables.

> [!watch] Returning a non-zero number from `main`
> Some tutorials end `main` with `return 1;` or use the exit code to report an answer. On a judge, any exit code other than 0 means Runtime error. End with `return 0;` or let `main` end without a `return`.

> [!watch] Two `main` functions, or none
> Every program needs exactly one `main`. If you paste a second program into the same file, the compiler complains that `main` is defined twice. If you delete `main` by accident, the linker complains that it cannot find it.

### Check yourself

**1. In one sentence each, what are the source code, the compiler and the executable?**

<details class="answer">
<summary>Text, translator, result</summary>

The source code is the text you write in C++, saved in a `.cpp` file. The compiler is the program (`g++` here) that checks that text and translates it into machine code. The executable is the file of machine code it produces, which is what actually runs.

</details>

**2. You edit** `hello.cpp` **to print your name, save it, and type** `./hello`**. It still prints "Hello, World!". What went wrong?**

<details class="answer">
<summary>Ask which file changed</summary>

You ran the old executable. Saving changes only the source file. Compile again (`g++ hello.cpp -o hello`) and then run it, and the new text appears.

</details>

**3. True or false, with a reason:** `hello.exe` **compiled on Windows will run on a friend's Mac.**

<details class="answer">
<summary>Ask who can read machine code</summary>

False. An executable holds machine code for one kind of processor and operating system. Your friend needs the source file and a compiler on the Mac; the same source should then compile and run there.

</details>

**4. Predict the exit code. A program's** `main` **prints the right answer and then ends with** `return 1;`**. What exit code does it give back, and what verdict does a judge give?**

<details class="answer">
<summary>The judge reads one number first</summary>

The exit code is 1. A judge treats any non-zero exit code as a failure, so the verdict is Runtime error, even though the printed answer is right.

</details>

**5. Which step of compiling does each of these: (a) pastes the contents of** `iostream` **into your file; (b) reports that a semicolon is missing; (c) joins your code with the library's code for printing?**

<details class="answer">
<summary>Pastes, checks, joins</summary>

(a) The preprocessor. (b) The compiler proper, which checks grammar and types. (c) The linker, which combines object files and library code into one executable.

</details>

**6. Explain it back: in three sentences, why do contest programmers use a compiled language like C++?**

<details class="answer">
<summary>Think of speed, early checks and the judge</summary>

A compiled program is translated once, before it runs, so it runs at full speed with no translator in the way, and the optimiser makes it faster still. The compiler also checks every line before the program runs, catching many mistakes early. Judges set time limits with compiled languages in mind, so C++ gives the most room.

</details>

### Change one thing

Compile `hello.cpp` once and keep the executable. Now change one thing on paper each time, and say what `./hello` prints when you run it straight away.

1. You change the text to `Good morning!`, save, and do **not** compile. The executable is untouched, so it still prints `Hello, World!`.
2. You delete `hello.cpp` completely. The executable is a separate file, so it runs exactly as before.
3. You delete `hello.exe` instead. Now there is nothing to run, and the source cannot run by itself. One compile brings it back.

The same three questions settle most first-week confusion. Which file did I change? Which file am I running? When did the second one last get built from the first?

### What comes next

You know what a compiler is and what it produces. The rest of this article sets up everything around it:
- installing g++ and an editor, and checking that they work ([[LNG-01.02]]);
- the terminal, where you will compile and run everything ([[LNG-01.03]]);
- the compile command, its options, and reading error messages and warnings ([[LNG-01.04]]);
- the checking build that catches silent mistakes, and a bigger stack ([[LNG-01.05]]);
- running programs with input files, comparing outputs and timing them ([[LNG-01.06]]).

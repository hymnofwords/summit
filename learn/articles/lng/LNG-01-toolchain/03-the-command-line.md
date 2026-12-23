---
id: LNG-01.03
title: "The command line"
level: L0
hard: false
prereqs: ["LNG-01.02"]
cues: ["what is a terminal", "what is a shell", "bash commands for beginners", "cd ls mkdir", "what does cd .. mean", "absolute and relative path", "powershell equivalent of ls", "command not found", "why ./ before program name", "path with spaces", "delete a file from terminal", "tab completion", "stop a running program", "ctrl+c"]
---
> [!story] A black window and a blinking cursor
> At the IOI, and at many other onsite contests, you sit down at a computer you have never seen before. Laaksonen describes it in *Guide to Competitive Programming*: Linux, a few compilers, a few editors, and possibly no graphical tools you know [[book:GCP:332|(p. 325)]]. There is a window with a blinking cursor in it. Everything you need to do in the next five hours goes through that window: make a folder, write a file, compile it, run it on a test, compare the output.
>
> At home it is the same, only less scary. Every compile command and every test run in this article is typed into that window. This section teaches the dozen commands you need, on bash and on Windows PowerShell, and the ideas underneath them: where you are, how to name a file, and how the window finds a program.

### The picture: a receptionist in a building of rooms

> [!picture] You talk to a receptionist who does exactly what you say
> Picture a large building. It has rooms, and some rooms have smaller rooms inside them. You stand in one room at a time. There is a receptionist with you who follows instructions to the letter. Say "list what is in this room" and they read out the names on every box and door. Say "go into the room called tests" and you both walk through that door. Say "shred the letter called a.cpp" and it is shredded, with no "are you sure?".
>
> | The building | The terminal |
> |---|---|
> | Rooms inside rooms | Folders inside folders (also called directories) |
> | The room you are standing in | The **current folder** |
> | The receptionist who does exactly what you say | The **shell**, the program that reads your commands |
> | "Which room am I in?" | `pwd` (print working directory) |
> | "What is in this room?" | `ls` (list) |
> | "Go through the door called tests" | `cd tests` (change directory) |
> | "Go back out to the room this one is in" | `cd ..` |
> | The full postal address, starting from the street | An **absolute path**: `/tmp/lng01/contest`, or `C:\cp\contest` on Windows |
> | "The room next to this one" | A **relative path**: `../contest` |
> | Shredding a letter: there is no undo | `rm`: there is no recycle bin |
> | Asking for "the hello program" makes the receptionist check an official list of buildings, not this room | Typing `hello` searches only the PATH; `./hello` means "the one in this room" |
>
> The picture has limits. They are listed under "Where the picture breaks", further down.

### The idea in plain words

A **terminal** is a window where you type commands as text. Inside it runs a **shell**, a program that reads each line you type, works out what you asked, runs it, and shows what it printed. The text it shows before your cursor, such as `$` or `PS C:\cp>`, is the **prompt**: it means "ready for the next command".

The shell always has a **current folder**, the place where it looks for files unless you name another folder. Most commands are a name followed by **arguments**, the things the command should work on, separated by spaces: in `cp old.cpp new.cpp` the command is `cp` and the arguments are `old.cpp` and `new.cpp`. Learn a dozen of these commands and you can do everything a contest needs.

### Which terminal to use

There are three shells on a Windows computer set up as in [[LNG-01.02]]:
- **bash**, from the MSYS2 UCRT64 terminal or from Git Bash. It uses the same commands as Linux and macOS, as contest machines and as Laaksonen's examples. Learn's sessions use it.
- **PowerShell**, Windows' modern shell. Its own commands have longer names (`Get-ChildItem`), but it accepts many short ones too (`ls`, `cd`, `cat`). It has one trap for contest work, covered in [[LNG-01.06]]: it does not support `<` for input files.
- **cmd**, the old Command Prompt. It still works and runs programs from the current folder without `./`. It is shown here only where it differs.

On Linux, macOS and WSL the default shell is bash or its close cousin zsh, and everything in the bash column below works there.

If you can choose, use bash. Everything you learn in it works unchanged on a contest machine.

### Paths: how to name a file

A **path** is the name of a file together with the folders that lead to it.
- An **absolute path** starts from the top of the disk: `/tmp/lng01/contest/hello.cpp` in bash, `C:\lng01ps\contest\hello.cpp` in Windows style. It means the same thing whatever your current folder is.
- A **relative path** starts from the current folder: `hello.cpp` means "hello.cpp in this folder", `tests/1.in` means "1.in inside the folder tests, inside this folder".
- `.` means "this folder" and `..` means "the folder this one is inside". So `../hello.cpp` is "hello.cpp one level up".
- `~` means your home folder, the one with your user name, in bash and in PowerShell.

Windows separates folders with a backslash `\`, Linux and macOS with a forward slash `/`. Bash on Windows uses `/` and writes the drive `C:` as `/c`, so `C:\cp` is `/c/cp` there. PowerShell accepts both slashes.

![You stand in contest. Two dots mean lng01 above it, one dot means contest itself, and ../hello.cpp names the file next to contest.](img/folders.svg)

A space inside a name splits it into two arguments, unless you put the whole name in quotes. The session below shows what happens when you forget.

### Example: building a contest folder in bash

Here is a real bash session on this computer. Lines beginning with `$` were typed; the rest is what came back. (When a command's output goes to a file, as in this recording, `ls` prints one name per line; in a real terminal window it may print them side by side.)

```output
$ mkdir contest
$ cd contest
$ pwd
/tmp/lng01/contest
$ touch a.cpp b.cpp
$ ls
a.cpp
b.cpp
$ cp ../hello.cpp hello.cpp
$ mv b.cpp c.cpp
$ ls
a.cpp
c.cpp
hello.cpp
$ rm a.cpp
$ ls
c.cpp
hello.cpp
```

What each line did:
- `mkdir contest` made a new folder called contest in the current folder. `cd contest` went into it, and `pwd` printed the absolute path of where we now are.
- `touch a.cpp b.cpp` made two empty files. (Its real job is to update a file's date; on a file that does not exist yet it creates it.)
- `cp ../hello.cpp hello.cpp` copied Hello World from the folder above into this one. The first argument is the source, the second the destination.
- `mv b.cpp c.cpp` **renamed** b.cpp to c.cpp. `mv` means move; moving a file to a new name in the same folder is a rename.
- `rm a.cpp` deleted a.cpp. It did not go to a recycle bin. It is gone.

Next, looking inside files. These are the commands Laaksonen lists for a contest machine [[book:GCP:333|(pp. 326–327)]]:

```output
$ cat hello.cpp
#include <iostream>

int main() {
    std::cout << "Hello, World!\n";
}
$ head -n 3 hello.cpp
#include <iostream>

int main() {
$ tail -n 2 hello.cpp
    std::cout << "Hello, World!\n";
}
$ wc hello.cpp
 5 10 72 hello.cpp
$ grep cout hello.cpp
    std::cout << "Hello, World!\n";
```

- `cat` printed the whole file. With a big test file, that floods the screen, which is why `head` and `tail` exist.
- `head -n 3` printed the first 3 lines, `tail -n 2` the last 2. Use them to peek at a large input or output.
- `wc` (word count) printed lines, words and characters: 5 lines, 10 words, 72 characters. `wc -l` alone gives the lines, a quick way to check that an output has the right number of answers.
- `grep cout` printed every line that contains the text `cout` [[book:GCP:335|(p. 328)]]. With `-n` it also prints the line numbers.

Then moving between folders, and the two errors that catch everyone:

```output
$ mkdir tests
$ cd tests
$ pwd
/tmp/lng01/contest/tests
$ cd ..
$ rmdir tests
$ cd .. && pwd
/tmp/lng01
$ cd ./contest && pwd
/tmp/lng01/contest
$ mkdir "my folder" && ls
c.cpp
hello.cpp
my folder
$ cd my folder
bash: line 1: cd: too many arguments
$ cd "my folder" && pwd && cd ..
/tmp/lng01/contest/my folder
$ hello
bash: line 1: hello: command not found
$ ./hello
bash: line 1: ./hello: No such file or directory
$ g++ hello.cpp -o hello && ./hello
Hello, World!
```

- `cd ..` went up one level, and `rmdir tests` removed the now empty folder. `rmdir` refuses to remove a folder that still has files in it, which is a small safety net.
- `&&` joins two commands: the second runs only if the first worked. `cd .. && pwd` moved up and then showed where we landed.
- `cd my folder` without quotes gave **two** arguments, `my` and `folder`, and `cd` complained. With quotes it worked.
- `hello` on its own: "command not found". Bash looked for a program called hello in the PATH folders ([[LNG-01.02]]), not in the current folder.
- `./hello`: "No such file or directory". Now bash did look in the current folder, but nothing had been compiled in this folder yet.
- After compiling, `./hello` ran.

> [!pause] Quick check
> You are in `/tmp/lng01/contest`. What does `cd ../contest` do, and where are you afterwards?
>
> <details class="answer">
> <summary>Follow the two steps one at a time</summary>
>
> It goes up one level to `/tmp/lng01`, then into `contest` again, so you end where you started: `/tmp/lng01/contest`. The session above ran the same kind of round trip with an absolute path.
>
> </details>

### Example: the same jobs in PowerShell

Here are the same jobs in Windows PowerShell on this computer. Each `PS>` line was typed in the folder `C:\lng01ps`:

```output
PS> New-Item -ItemType Directory contest | Out-Null; Set-Location contest; Get-Location

Path              
----              
C:\lng01ps\contest

PS> Set-Location contest; New-Item a.cpp, b.cpp | Out-Null; Get-ChildItem -Name
a.cpp
b.cpp
PS> Set-Location contest; Copy-Item ..\hello.cpp hello.cpp; Move-Item b.cpp c.cpp; Remove-Item a.cpp; Get-ChildItem -Name
c.cpp
hello.cpp
PS> Set-Location contest; Get-Content hello.cpp -TotalCount 2
#include <iostream>

PS> Set-Location contest; Select-String cout hello.cpp

hello.cpp:4:    std::cout << "Hello, World!\n";
```

PowerShell commands have the form verb-noun: `Get-Location`, `Set-Location`, `New-Item`, `Copy-Item`, `Move-Item`, `Remove-Item`, `Get-Content`, `Select-String`. `| Out-Null` threw away the information `New-Item` prints about each new item, to keep the session short. `Select-String` is PowerShell's grep, and it shows the line number too. PowerShell also understands `ls`, `cd`, `cp`, `mv`, `rm`, `cat` and `mkdir` as other names for its own commands, so the bash habits mostly work; `ls contest` and `cat contest\hello.cpp` both worked in the same session.

### The commands you need

This table puts the bash command, the PowerShell one and what it does side by side. Laaksonen's list for contest machines is the bash column [[book:GCP:333|(pp. 326–329)]].

| Job | bash (Linux, macOS, Git Bash, MSYS2) | PowerShell |
|---|---|---|
| Where am I? | `pwd` | `Get-Location` (or `pwd`) |
| What is here? | `ls` | `Get-ChildItem` (or `ls`, `dir`) |
| Go into a folder / up one level | `cd tests` / `cd ..` | `Set-Location tests` (or `cd`) / `cd ..` |
| Make a folder | `mkdir tests` | `New-Item -ItemType Directory tests` (or `mkdir`) |
| Make an empty file | `touch a.cpp` | `New-Item a.cpp` |
| Copy a file | `cp old.cpp new.cpp` | `Copy-Item old.cpp new.cpp` (or `cp`) |
| Move or rename | `mv old.cpp new.cpp` | `Move-Item old.cpp new.cpp` (or `mv`) |
| Delete a file | `rm a.cpp` | `Remove-Item a.cpp` (or `rm`) |
| Delete an empty folder | `rmdir tests` | `Remove-Item tests` |
| Show a file | `cat in.txt` | `Get-Content in.txt` (or `cat`) |
| First / last lines | `head -n 5 in.txt` / `tail -n 5 in.txt` | `Get-Content in.txt -TotalCount 5` / `-Tail 5` |
| Lines containing a word | `grep cout a.cpp` | `Select-String cout a.cpp` |
| Count lines, words, characters | `wc in.txt` | `Get-Content in.txt \| Measure-Object -Line -Word -Character` |
| Run a program in this folder | `./a` | `.\a.exe` (or `.\a`) |

### Keys that save time

- **Tab completes names.** Type `cd con` and press Tab: the shell fills in `contest/` if only one name starts that way. Press it twice to see every match. Completion also avoids typos in long file names.
- **The up arrow brings back earlier commands.** After a failed compile, press Up, change nothing, and press Enter to compile again after you fix the code. Most of a contest is spent pressing Up and Enter.
- **Ctrl+C stops a running program** [[book:GCP:335|(p. 328)]]. Use it when your program runs forever, or when it sits waiting for input you did not mean to type. In many terminals Ctrl+C is not "copy": select text and use the right mouse button, or Ctrl+Shift+C.
- **Ending typed input.** When a program reads input from the keyboard, it needs a signal that the input is over. In Linux and macOS terminals that is Ctrl+D. In Windows console windows (cmd and PowerShell) it is Ctrl+Z followed by Enter. If one does nothing, try the other. Laaksonen uses this to create a small file by typing: `cat > in.txt`, the lines of the file, then Ctrl+D [[book:GCP:335|(p. 328)]]. ([[LNG-01.06]] shows a way to make test files that needs no special key.)

> [!booknote] Keyboard layouts at the IOI
> Laaksonen notes that at the IOI you usually get a local keyboard or an American one, and that you may bring your own keyboard. On Linux the command `setxkbmap` changes the layout; for example `setxkbmap fi` switches to Finnish [[book:GCP:336|(p. 329)]]. Brackets, braces and the `|` key move around between layouts, so try the contest keyboard during the practice session.

### Why commands instead of clicks

> [!why] Why typing commands is worth learning
> Clicking through folders works for one file. Contest work repeats the same small jobs hundreds of times: compile, run on test 1, run on test 2, compare, fix, compile again. A typed command can be repeated with two keys (Up, Enter), and it does exactly the same thing every time.
>
> Commands are also exact. "Run hello with the input from 1.in and save what it prints in out.txt" is one line in a terminal and a long search through menus anywhere else. And commands can be put in a file and run as a script, which is how Learn's own test runs, and the stress tests of later articles, are done.
>
> Finally, the terminal is the one tool that is the same everywhere: on your laptop, on a friend's computer, on the IOI machine and on the judge.

### Where the picture breaks

- A real receptionist would ask "are you sure?" before shredding. `rm` and `Remove-Item` never ask (unless you add `-i` in bash). Some commands overwrite files without warning too, for example `cp` and `mv` onto an existing name.
- A receptionist understands "the room on the left, roughly". The shell needs the exact name. On Linux and macOS it even cares about capital letters: `Hello.cpp` and `hello.cpp` are two different files there. Windows treats them as the same name.
- In the building you can only be in one room. A terminal can open more windows, and each window has its **own** current folder.
- The receptionist's "official list of buildings" is the PATH from [[LNG-01.02]], and it differs between shells: cmd looks in the current folder first, bash and PowerShell do not. That is why `minutes.exe` works in cmd while PowerShell needs `.\minutes.exe`.

### Mistakes and misconceptions

> [!watch] Deleting with `rm` and expecting a recycle bin
> `rm` and `Remove-Item` delete at once. `rm *.cpp` deletes every `.cpp` file in the folder. Before any delete with a `*`, run `ls` with the same pattern first to see what it would hit.

> [!watch] Forgetting quotes around a name with spaces
> `cd my folder` passes two arguments and fails. Use quotes, `cd "my folder"`, or better, never put spaces in folder names you use for contests: `C:\cp\cf-1915`, not `C:\My Contest Files\Problem A`.

> [!watch] Working in the wrong folder
> "No such file or directory" when the file is right there in your editor usually means the terminal is in a different folder. Run `pwd` and `ls` before anything else. In an editor's built-in terminal, the current folder is often the project folder, not the folder of the file you have open.

> [!watch] Forgetting `./` in bash, or `.\` in PowerShell
> `hello` searches the PATH, not the current folder, and fails with "command not found" in bash or "is not recognized" in PowerShell. Write `./hello` in bash and `.\hello` in PowerShell.

> [!watch] Mixing up the shells
> A command copied from a Linux guide may fail in PowerShell (`head`, `grep` and `touch` are not there) and a PowerShell command will fail in bash. Check which shell your terminal is running: the prompt `PS C:\…>` means PowerShell, `$` usually means bash.

> [!watch] Pressing Ctrl+C to copy and stopping your program
> In a terminal, Ctrl+C usually means "stop the running program". If you wanted to copy the output, select it and use the right mouse button or Ctrl+Shift+C.

> [!watch] Overwriting a file with `cp` or `mv`
> `cp a.cpp b.cpp` replaces b.cpp without asking if it already exists. A tired `mv` after midnight has destroyed many a solution. Keep each problem in its own file with a clear name, and copy before you experiment.

### Check yourself

**1. You type** `ls` **and see** `a.cpp b.cpp tests`**. Then you type** `cd tests` **followed by** `ls`**, and see nothing. Where are you, and what do you type to get back?**

<details class="answer">
<summary>Which folder did cd take you into?</summary>

You are inside the folder `tests`, which is empty. Type `cd ..` to go back up to the folder that holds a.cpp and b.cpp.

</details>

**2. Predict the output. In bash, in an empty folder, you type** `touch x.txt`**, then** `mv x.txt y.txt`**, then** `ls`**. What does** `ls` **print?**

<details class="answer">
<summary>mv changes a name</summary>

In the initially empty folder, `ls` prints `y.txt`. The command `touch x.txt` creates the file and `mv x.txt y.txt` changes its name. A copy command would have left both names in the listing.

</details>

**3. You compiled** `solve.cpp` **into** `solve.exe` **in the current folder. Why does** `solve` **fail in bash and in PowerShell, but** `solve.exe` **works in cmd?**

<details class="answer">
<summary>Where does each shell look?</summary>

Bash and PowerShell look for programs only in the PATH folders, not in the current folder, so they need `./solve` or `.\solve`. Cmd checks the current folder first, so `solve.exe` (or `solve`) works there.

</details>

**4. What is the difference between** `/tmp/lng01/contest/hello.cpp` **and** `../contest/hello.cpp`**?**

<details class="answer">
<summary>Where does each path start?</summary>

The first is an absolute path: it names the file from the top of the disk and means the same thing from any folder. The second is a relative path: it starts from the current folder, goes up one level, then into `contest`. It points at the right file only if you are standing in a folder next to `contest`.

</details>

**5. True or false, with a reason:** `rmdir tests` **is a safe way to remove a folder full of old test files.**

<details class="answer">
<summary>Read the name of the command again</summary>

False, in the sense that it will not work: `rmdir` only removes **empty** folders, and it refuses when files are inside. That refusal is a small safety net. To delete the files you must remove them first, deliberately.

</details>

**6. Explain it back: in three sentences, why is the terminal worth learning for contest work?**

<details class="answer">
<summary>Repeat, be exact, be anywhere</summary>

Contest work repeats the same small jobs again and again, and a typed command can be repeated exactly with Up and Enter. Commands say precisely which file, which input and which output, and they can be saved in scripts. The terminal is the same on your computer, on onsite contest machines and on the judge, so the skill carries everywhere.

</details>

### Change one thing

Look at the folder picture again. You stand in `contest` and type `cp ../hello.cpp hello.cpp`. This copies the upper file over the one beside you. Now type `cd ..` first and then run the **same** command. What happens?

You are now in `lng01`, so `..` means the folder above `lng01`. There is no `hello.cpp` up there, and `cp` complains that the file does not exist. The command did not change. The place you stood in did. Before a command with a relative path, and above all before `rm`, run `pwd`.

---
id: QT-B10.FRAME
title: "Overview: graduating from notebooks to reliable research software"
level: L0
version: 1
status: numerically_verified
---

Six months ago you found something good, and you want to run it again. The notebook opens. The first cell fails, since a file has moved. You repair that, and a package has been updated. You repair that too, and it runs. The result is 0.7. In your notes it says 1.1.

Which one is right? You cannot find out. The old version no longer exists.

This topic collects the habits that prevent it. They cost perhaps an hour at the start of a study. The goal can be tested: **somebody else runs your study in another folder and gets your numbers.**

| Lesson | What can change behind your back |
|---|---|
| 01 | where the files are, and who can see them |
| 02 | the version of Python and its packages |
| 03 | a long script that nobody can check |
| 04 | random numbers, and two changes made at once |
| 05 | everything you forgot to write down |

> [!pause] Before you start
> A script starts with `open("data/prices.csv")`. It works in your project folder. Started from another folder, it says that the file does not exist. The file has not moved. Why?

<details class="answer">
<summary>Answer</summary>

A path like this is looked up from the folder **you are in** when you start the script, not from the folder where the script is stored. You are now somewhere else, and there is no `data` folder there. Lesson 01 shows two ways around it.
</details>

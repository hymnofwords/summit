# Stacks & Queues
icon: stack
tier: 1
order: 2
needs:
line: Newest out first or oldest out first: containers for matching, undoing and waiting in line.
---
Think of a pile of plates: you put a plate on top and you take the top one off. That is a stack, last in and first out. A queue is the line at a shop: whoever came first is served first. A deque is open at both ends. All three add and remove at their working ends in constant time.

| | C++ | Python | Java |
| --- | --- | --- | --- |
| Stack | `vector` or `stack` | `list` | `ArrayDeque` |
| Queue | `queue` | `collections.deque` | `ArrayDeque` |
| Deque | `deque` | `collections.deque` | `ArrayDeque` |

A stack fits everything that is nested or can be undone: closing brackets, evaluating an expression, neighbours that cancel each other. A queue fits work that waits in order of arrival: taking turns, going around a circle, visiting a graph level by level. One warning: never remove from the front of an ordinary array. Every other element has to move one place, so each removal costs $O(n)$.

| Operation | Stack | Queue | Deque |
| --- | --- | --- | --- |
| Add and remove at the working end | $O(1)$ | $O(1)$ | $O(1)$ |
| Look at the next item | $O(1)$ | $O(1)$ | $O(1)$ |
| Add and remove at the other end | not possible | not possible | $O(1)$ |

Ask yourself in which order the stored things must come back. Newest first means a stack. Oldest first means a queue. If that order is the whole difficulty of a task, the container solves it for you.

The ladder opens with matching brackets and neighbours that vanish in pairs. Then come evaluating expressions, unfolding nested repeats and undo with redo. Two queue problems close it: walking around a circle and a duel in turns.

=== valid-parentheses | bronze | core
You get a string `s` made only of the brackets `(`, `)`, `[`, `]`, `{` and `}`. It is correct when every opening bracket is closed by a bracket of its own kind, in the right order, and no closing bracket is left without a partner. Return `true` if `s` is correct. The empty string is correct.
@sig bool bracketsMatch(string s)
@ex s = "{[]()}" => true :: The outer pair holds two complete pairs.
@ex s = "[(])" => false :: The round bracket is still open when the square one closes.
@ex s = "((" => false :: Two brackets are never closed.
@lim
- `s` has 0 to 100,000 characters
@lesson
## Idea

A closing bracket always belongs to the opening bracket that was opened last and is still waiting. "Last in, first out" is exactly what a stack does. So push every opening bracket. At a closing one, take the top and check that the two fit.

```cpp
bool bracketsMatch(string s) {
    string open;                                   // a string works as a stack
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') { open.push_back(c); continue; }
        char want = c == ')' ? '(' : c == ']' ? '[' : '{';
        if (open.empty() || open.back() != want) return false;
        open.pop_back();
    }
    return open.empty();
}
```

Time $O(n)$. A string like `((((` keeps everything on the stack, so the memory is $O(n)$ in the worst case.

## Why counting is not enough

With only one kind of bracket you could count: plus one for open, minus one for closed, never below zero, zero at the end. With two kinds this fails. In `([)]` every count looks fine at every step, yet the string is wrong. Counts know how many brackets are open, but not which one must close next. The stack knows both.

## Mistakes to avoid

- Test for an empty stack before you look at its top. A string that starts with `)` crashes otherwise.
- Do not forget the brackets that are left over. `((` never causes a mismatch, so the last line has to check that nothing is waiting.
- Compare with the right partner. "Some opening bracket is on top" would accept `(]`.

## Try next

Find the length of the longest correct piece inside a string. The stack still helps, but now you should push something other than the bracket. What?

=== cascading-adjacent-pair-removal | bronze
You get a string `s` of lowercase letters. Two neighbours cancel if they are next to each other in the alphabet, such as `cd` or `dc`, or if they are `a` and `z` in either order. No other pair cancels, so `by` stays.

Again and again, the leftmost pair that cancels is removed. The letters around it become neighbours and may cancel in turn. Return what is left when no pair cancels any more. That can be the empty string.
@sig string cancelNeighbours(string s)
@ex s = "kmnl" => "" :: mn goes first, then k and l meet and go too.
@ex s = "azbx" => "bx" :: a and z cancel. b and x do not.
@ex s = "abc" => "c" :: The leftmost pair is ab, so c is left, not a.
@lim
- `s` has 1 to 100,000 lowercase letters
@lesson
## Idea

Doing it literally means searching from the start after each removal, which is $O(n^2)$. A stack does the same work in one pass. It holds the letters that have survived so far. Compare each new letter with the top: if they cancel, both disappear, otherwise the new letter goes on top.

```cpp
string cancelNeighbours(string s) {
    string kept;
    for (char c : s) {
        int gap = kept.empty() ? 0 : abs(kept.back() - c);
        if (gap == 1 || gap == 25) kept.pop_back();
        else kept.push_back(c);
    }
    return kept;
}
```

Time and memory are $O(n)$, and the stack itself is the answer.

## Why one pass gives the same result

At every moment the stack contains no pair that cancels. A push keeps that true, because we only push when the top does not cancel with the new letter. A pop keeps it true as well. And after a pop, the letter below becomes the top and waits for the next letter: that is the chain reaction from the task, with no extra code. The pass also meets the pairs from left to right, just as the rule demands.

## The a and z case

Their codes differ by 25, and no other two letters are that far apart. Write the two conditions plainly, `gap == 1 || gap == 25`. Clever remainder formulas tend to let in pairs that should stay.

## Mistakes to avoid

- Always compare with the top of the stack, not with the previous letter of the input. After a removal these two are different.
- A new letter removes at most one other letter. Do not test it again against the next top: it is already gone.

## Try next

Let two equal letters cancel instead. Which strings then vanish completely?

=== total-after-list-operations | bronze
A list starts empty. You get an array `operations` of strings and carry them out in order:

- a whole number such as `"7"` or `"-3"`: add it to the end of the list
- `"D"`: add twice the last number
- `"+"`: add the sum of the last two numbers
- `"C"`: remove the last number

Return the sum of all numbers in the list at the end. Each operation can always be done.
@sig int sumAfter(vector<string>& operations)
@ex operations = ["4","D","+","C","-1"] => 11 :: The list grows to 4, 8, 12. C removes the 12, then -1 is added: 4 + 8 - 1 = 11.
@ex operations = ["6","C"] => 0 :: The list is empty again.
@lim
- 1 to 1,000 operations
- Each number is between -30,000 and 30,000
- All values and the answer fit in a 32-bit integer
@lesson
## Idea

Every operation touches only the end of the list, so the list is a stack. Keep it exactly as described and add everything up at the end.

```cpp
int sumAfter(vector<string>& operations) {
    vector<int> list;
    for (auto& op : operations) {
        if (op == "C") list.pop_back();
        else if (op == "D") list.push_back(2 * list.back());
        else if (op == "+") list.push_back(list.back() + list[list.size() - 2]);
        else list.push_back(stoi(op));
    }
    return accumulate(list.begin(), list.end(), 0);
}
```

Each step is $O(1)$, so the whole run is $O(n)$.

You do not need a special stack type for this. In most languages the everyday growing array is already a stack, as long as you only use its end. That also lets `"+"` look at the second to last value.

## A running total is not enough

It is tempting to keep only the sum. But `"C"` must take away the last number, and to take it away you must still know it. It may even be a number that `"D"` or `"+"` made:

| Operation | List afterwards |
| --- | --- |
| `"3"` | 3 |
| `"4"` | 3, 4 |
| `"+"` | 3, 4, 7 |
| `"C"` | 3, 4 |

After that, another `"+"` uses 3 and 4 again. Only the full list knows this.

## Mistakes to avoid

Check for the three special words first and treat everything else as a number. If you test for digits instead, `"-3"` fails because of its minus sign.

## Try next

In [[evaluate-token-expression]] an operator takes its two numbers off the stack. Why does `"+"` leave them in place here?

=== evaluate-token-expression | silver | core
You get a list `tokens` that spells an arithmetic expression in postfix form: first the two values, then the operator. For example `3 4 +` means 3 + 4. Return the value of the expression.

The operators are `+`, `-`, `*` and `/`. Each works on the two values produced last, and the older one stands on the left. Division drops everything after the decimal point, so -7 / 2 gives -3. The expression is always correct and never divides by zero.
@sig int postfixValue(vector<string>& tokens)
@ex tokens = ["9","4","-","2","*"] => 10 :: 9 - 4 = 5, then 5 * 2 = 10.
@ex tokens = ["8","-3","2","/","+"] => 7 :: -3 / 2 gives -1, then 8 + (-1) = 7.
@lim
- 1 to 10,000 tokens
- Each number is between -200 and 200
- All intermediate values fit in a 32-bit integer
@lesson
## Idea

The stack holds values that are finished but not used yet. A number goes on top. An operator takes the top two values, combines them and puts the result back. At the end exactly one value is left: the answer.

```cpp
int postfixValue(vector<string>& tokens) {
    vector<int> st;
    for (auto& t : tokens) {
        if (t.size() > 1 || isdigit(t[0])) { st.push_back(stoi(t)); continue; }
        int right = st.back(); st.pop_back();      // the newest value is the right one
        int left = st.back(); st.pop_back();
        if (t == "+") st.push_back(left + right);
        if (t == "-") st.push_back(left - right);
        if (t == "*") st.push_back(left * right);
        if (t == "/") st.push_back(left / right);
    }
    return st[0];
}
```

Time and memory are $O(n)$.

## Why postfix needs no brackets

In ordinary writing, `2 + 1 * 3` needs a rule about which operator goes first. In postfix the position decides. `2 1 + 3 *` adds first, because only 2 and 1 are on the stack when `+` arrives. `2 1 3 * +` multiplies first. What lies on the stack at that moment is the grouping. Many calculators and compilers work this way inside.

## Two details that cost points

- **Order.** The first value you take off is the right one. With `+` and `*` nobody notices a mix-up, so test your code with `-` and `/`.
- **Division.** C++, Java, Go and Rust already cut off towards zero. Python's `//` rounds down, so -7 // 2 is -4 there, and JavaScript gives -3.5. The mistake shows only with a negative number.

## Try next

Turn a normal expression with brackets into postfix form. You need a stack for the operators. When does an operator wait there, and when does it go straight to the output?

=== expand-bracket-repeats | silver
A string is packed with the rule `k[text]`, which means: write `text` exactly `k` times. Blocks can contain other blocks, and ordinary letters may stand between them. Unpack the string `s` and return the result.

The input is always well formed. Digits appear only as repeat counts, and there are no spaces.
@sig string unpack(string s)
@ex s = "x2[ab]y" => "xababy" :: Only ab is repeated.
@ex s = "2[z3[w]]" => "zwwwzwww" :: The inner block gives www, so the outer block repeats zwww.
@ex s = "10[a]" => "aaaaaaaaaa" :: A count can have more than one digit.
@lim
- `s` has 1 to 30 characters
- Each count is between 1 and 300
- The result has at most 100,000 letters
@lesson
## Idea

When a block opens, you have to put your current work aside: the text built so far and the count that belongs to the block. When the block closes, you pick up what you put aside last. So this is a stack again, and now it stores saved situations.

```cpp
string unpack(string s) {
    vector<pair<string, int>> saved;               // text before the block, its count
    string text;
    int count = 0;
    for (char c : s) {
        if (isdigit(c)) count = count * 10 + (c - '0');
        else if (c == '[') {
            saved.push_back({text, count});
            text.clear();
            count = 0;
        } else if (c == ']') {
            auto [before, times] = saved.back();
            saved.pop_back();
            string block = text;
            text = before;
            while (times--) text += block;
        } else text += c;
    }
    return text;
}
```

The work is proportional to the length of the output.

## Following `2[z3[w]]`

| Read | Saved | Text |
| --- | --- | --- |
| `2[` | ("", 2) | empty |
| `z` | ("", 2) | z |
| `3[` | ("", 2), ("z", 3) | empty |
| `w` | ("", 2), ("z", 3) | w |
| `]` | ("", 2) | zwww |
| `]` | nothing | zwwwzwww |

The stack is always as deep as the blocks are nested.

## It is recursion, written out

You could also write a function that calls itself at `[` and returns at `]`. The computer would then keep `text` and `count` of each level on its own call stack. Here you do it by hand. Whenever you want to replace recursion with a loop, ask what one call must remember. Here it is two things.

## Mistakes to avoid

- Set the count back to 0 after saving it. Otherwise the inner count in `2[a3[b]]` is read as 23.
- Repeat only the block, not the text before it.

## Try next

Allow a block without a number, meaning "twice". What changes in the code?

=== final-string-after-undo-redo | bronze
A text starts empty. You get an array `commands` and carry them out in order:

- `"type x"`: add the letter `x` to the end. After typing, nothing can be redone any more.
- `"undo"`: remove the last letter. With an empty text nothing happens.
- `"redo"`: put back the letter that was undone most recently and is not back yet. If there is none, nothing happens.

Return the final text.
@sig string editText(vector<string>& commands)
@ex commands = ["type h", "type o", "undo", "type i", "redo"] => "hi" :: Typing i makes the undone o unreachable, so redo does nothing.
@ex commands = ["type a", "type b", "undo", "undo", "redo"] => "a" :: a was undone last, so it comes back first.
@lim
- 1 to 100,000 commands
- Every typed letter is a lowercase letter
@lesson
## Idea

Use two stacks: the text, and the letters that were undone. Undo moves a letter from the first to the second. Redo moves it back.

```cpp
string editText(vector<string>& commands) {
    string text, undone;
    for (auto& c : commands) {
        if (c == "undo") {
            if (!text.empty()) { undone.push_back(text.back()); text.pop_back(); }
        } else if (c == "redo") {
            if (!undone.empty()) { text.push_back(undone.back()); undone.pop_back(); }
        } else {
            text.push_back(c[5]);                  // "type x": the letter is at position 5
            undone.clear();
        }
    }
    return text;
}
```

Each letter is typed once, and every command moves at most one letter, so everything is $O(n)$.

## Why both are stacks

Undo always wants the newest letter. Redo always wants the letter that was undone last. Neither ever asks for the oldest one. Picture a line of letters with a cursor in it: left of the cursor is the text, right of it are the undone letters, nearest first. The two commands just move the cursor.

## Why typing clears the second stack

When you type after an undo, you start a new future, and the old one no longer fits. In the first example, a redo that still knew the `o` would produce `hio`, a text nobody ever wrote. Your real editor forgets it too.

## Mistakes to avoid

Both undo and redo can meet an empty stack. The task says that nothing happens then, but in most languages taking from an empty stack crashes, so check first.

## Try next

Add the command `"undo 3"`, which undoes three letters at once. What should happen when only two are there? Do the two stacks still do the job?

=== every-second-removal-order | bronze
The numbers 1 to `n` stand in a circle. Start at 1 and go around: skip one number, remove the next one, skip one, remove the next one, and so on. Only numbers that are still there count. So 1 is skipped first and 2 is removed first. Go on until the circle is empty and return the numbers in the order in which they were removed.
@sig vector<int> removalOrder(int n)
@ex n = 5 => [2,4,1,5,3] :: Skip 1, remove 2, skip 3, remove 4, skip 5, remove 1, skip 3, remove 5, and 3 is last.
@ex n = 1 => [1]
@lim
- `n` is between 1 and 100,000
@lesson
## Idea

Walking around a circle means that whoever was passed longest ago is next. That is a queue. Skipping a number moves it from the front to the back. Removing a number takes it from the front for good.

```cpp
vector<int> removalOrder(int n) {
    queue<int> circle;
    for (int i = 1; i <= n; i++) circle.push(i);
    vector<int> order;
    while (!circle.empty()) {
        circle.push(circle.front());               // skip: to the back of the line
        circle.pop();
        order.push_back(circle.front());           // remove
        circle.pop();
    }
    return order;
}
```

There is no wrapping around to compute and no hole to jump over. Each round removes one number, so the time is $O(n)$.

## The last number needs no special case

If one number is left, it goes to the back of an otherwise empty queue, which is also the front, and is then removed. The same two lines work for every size, even for `n = 1`. If you walk around an array with index arithmetic instead, the end usually needs its own code.

## The front must be cheap

Each round takes from the front twice. A real queue does this in $O(1)$. If you use an ordinary array and shift everything one place, each removal costs $O(n)$ and the total becomes $O(n^2)$. For 100,000 numbers that is ten billion moves. In a language without a queue, keep the array and move a "front" index forward instead.

## Try next

Skip two numbers before each removal instead of one. Which single part of the code decides how many are skipped?

=== round-robin-elimination | silver
Two teams, A and B, stand in a line. The string `order` gives the team of each player. They act in this order, and after the last player the first one is next again. A player who is still in the game removes one player of the other team for good. If everybody left is from the player's own team, that team wins.

Everyone plays as well as possible for the own team, which means removing the opponent whose turn comes next. Return `"A"` or `"B"`, the team that wins.
@sig string winningTeam(string order)
@ex order = "BAA" => "A" :: The B removes the first A. The second A then removes the B.
@ex order = "ABAB" => "A" :: The first A removes the first B, the second A removes the second B.
@lim
- `order` has 1 to 10,000 letters, each `A` or `B`
@lesson
## Idea

Give each team a queue with the moments at which its players act. Compare the two fronts. The earlier one acts, removes the other, and gets in line again for the next round.

```cpp
string winningTeam(string order) {
    int n = order.size();
    queue<int> a, b;
    for (int i = 0; i < n; i++) (order[i] == 'A' ? a : b).push(i);
    while (!a.empty() && !b.empty()) {
        int x = a.front(), y = b.front();
        a.pop();
        b.pop();
        if (x < y) a.push(x + n);                  // acts again one full round later
        else b.push(y + n);
    }
    return a.empty() ? "B" : "A";
}
```

Every step removes one player for good, so there are fewer than $n$ steps and the time is $O(n)$.

## Why `+ n`

The numbers in the queues are times, not places. A player at place 3 acts at time 3, then at time 3 + $n$, and so on. With that, one comparison is right even when the players are in different rounds. If you pushed the plain 3 again, this player would seem to act before others who have not had their turn yet. Small tests do not show this mistake, because it needs a second round.

## Why removing the next opponent is best

Your turn is only good for removing one opponent. The opponent who acts soonest is the one who will hurt you soonest. Any other choice leaves that player free to remove one of yours before you act again. The best move is therefore always clear, and simulating it is enough.

## Looking back at this topic

| Problem | What is stored | What leaves |
| --- | --- | --- |
| [[valid-parentheses]] | open brackets | the partner |
| [[cascading-adjacent-pair-removal]] | survivors | the neighbour that cancels |
| [[evaluate-token-expression]] | unused values | two, for one result |
| [[expand-bracket-repeats]] | saved situations | the last one saved |
| [[every-second-removal-order]] | the circle | whoever waited longest |
| this one | times of the next turn | the earliest |

The container hardly changes. What you put into it is the real idea.

## Try next

Add a third team. Is it still clear whom to remove?

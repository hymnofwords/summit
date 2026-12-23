// notepad: q commands. "T c" types the lowercase letter c at the end, "B" deletes the last letter (nothing happens on empty text),
// "U" undoes the latest change still in effect, "R" redoes the latest undone change. Any new T or B that really changes
// the text cancels all redos. Undo or redo with nothing to undo or redo does nothing. Print the final text, or - if it is empty.
#include <bits/stdc++.h>
using namespace std;
struct Action { char kind, ch; };                            // 'T' = typed ch, 'E' = erased ch
int main() {
    int q;
    scanf("%d", &q);
    string text;
    vector<Action> undoStack, redoStack;
    while (q--) {
        char cmd[4];
        scanf("%s", cmd);
        if (cmd[0] == 'T') {
            char c[4];
            scanf("%s", c);
            text.push_back(c[0]);
            undoStack.push_back({'T', c[0]});
            redoStack.clear();
        } else if (cmd[0] == 'B') {
            if (text.empty()) continue;
            undoStack.push_back({'E', text.back()});
            text.pop_back();
            redoStack.clear();
        } else if (cmd[0] == 'U') {
            if (undoStack.empty()) continue;
            Action a = undoStack.back();
            undoStack.pop_back();
            if (a.kind == 'T') text.pop_back(); else text.push_back(a.ch);
            redoStack.push_back(a);
        } else {
            if (redoStack.empty()) continue;
            Action a = redoStack.back();
            redoStack.pop_back();
            if (a.kind == 'T') text.push_back(a.ch); else text.pop_back();
            undoStack.push_back(a);
        }
    }
    printf("%s\n", text.empty() ? "-" : text.c_str());
}

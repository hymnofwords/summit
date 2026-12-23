// DS-03.03: undo and redo with two stacks. Undo walks back through what you did; redo walks forward again.
#include <bits/stdc++.h>
using namespace std;

// [region backspace-line]
// The simplest undo: a line typed with '#' meaning "backspace". The text so far is the stack.
string typedLine(const string& keys) {
    string text;
    for (char c : keys) {
        if (c == '#') { if (!text.empty()) text.pop_back(); }
        else text.push_back(c);
    }
    return text;
}
// [endregion]

// [region editor]
// An editor with type, backspace, undo and redo. Each change is remembered as a small record that can be reversed.
// A new change throws away everything that could still be redone, exactly like a real editor.
struct Action { char kind; char ch; };            // kind 'T' = typed ch at the end, 'E' = erased ch from the end
struct Editor {
    string text;
    vector<Action> undoStack, redoStack;
    void type(char c) { text.push_back(c); undoStack.push_back({'T', c}); redoStack.clear(); }
    void backspace() {
        if (text.empty()) return;                 // nothing happened, so nothing is recorded
        undoStack.push_back({'E', text.back()});
        text.pop_back();
        redoStack.clear();
    }
    void undo() {
        if (undoStack.empty()) return;
        Action a = undoStack.back(); undoStack.pop_back();
        if (a.kind == 'T') text.pop_back(); else text.push_back(a.ch);     // reverse the change
        redoStack.push_back(a);
    }
    void redo() {
        if (redoStack.empty()) return;
        Action a = redoStack.back(); redoStack.pop_back();
        if (a.kind == 'T') text.push_back(a.ch); else text.pop_back();     // do the change again
        undoStack.push_back(a);
    }
};
// [endregion]

// [region snapshots]
// A second opinion that is easy to believe: keep every state of the text in a list and move a position along it.
struct SnapshotEditor {
    vector<string> states{""};
    int at = 0;
    void push(const string& s) { states.resize(at + 1); states.push_back(s); ++at; }
    void type(char c) { push(states[at] + c); }
    void backspace() { if (!states[at].empty()) push(states[at].substr(0, states[at].size() - 1)); }
    void undo() { if (at > 0) --at; }
    void redo() { if (at + 1 < (int)states.size()) ++at; }
    const string& text() const { return states[at]; }
};
// [endregion]

int main() {
    cout << "Keys with # as backspace:\n\n| keys | text |\n|---|---|\n";
    for (string k : {string("ab#c"), string("###a"), string("abc###"), string("x#y#z")})
        cout << "| `" << k << "` | " << (typedLine(k).empty() ? string("(empty)") : typedLine(k)) << " |\n";
    assert(typedLine("ab#c") == "ac" && typedLine("###a") == "a" && typedLine("abc###").empty() && typedLine("x#y#z") == "z");

    cout << "\nAn editing session (T = type, B = backspace, U = undo, R = redo):\n\n| step | command | text | undo stack | redo stack |\n|---:|---|---|---:|---:|\n";
    Editor e;
    string script = "Ta Tb Tc B U U R Tx R U U U U";
    istringstream in(script);
    string cmd;
    int step = 0;
    while (in >> cmd) {
        if (cmd[0] == 'T') e.type(cmd[1]);
        else if (cmd == "B") e.backspace();
        else if (cmd == "U") e.undo();
        else e.redo();
        cout << "| " << ++step << " | " << cmd << " | " << (e.text.empty() ? string("(empty)") : e.text) << " | " << e.undoStack.size() << " | " << e.redoStack.size() << " |\n";
    }
    assert(e.text.empty());

    mt19937 rng(20270105);
    long long commands = 0;
    for (int round = 0; round < 3000; ++round) {
        Editor a;
        SnapshotEditor b;
        for (int i = 0; i < 40; ++i, ++commands) {
            int c = rng() % 10;
            if (c < 4) { char ch = 'a' + rng() % 3; a.type(ch); b.type(ch); }
            else if (c < 6) { a.backspace(); b.backspace(); }
            else if (c < 8) { a.undo(); b.undo(); }
            else { a.redo(); b.redo(); }
            assert(a.text == b.text());
        }
    }
    cout << "\nThe two-stack editor matched the list-of-snapshots editor on " << commands << " random commands.\n";
}

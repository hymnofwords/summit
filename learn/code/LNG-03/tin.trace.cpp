// LNG-03.04 Trace: what each attempt to read does, and what the stream reports afterwards.
#include <bits/stdc++.h>
using namespace std;

void table(const string& text) {
    string shown;
    for (char c : text) shown += c == ' ' ? "·" : c == '\n' ? "⏎" : string(1, c);
    cout << "Input: `" << shown << "`\n\n";
    cout << "| Attempt | Result | x afterwards | `cin.eof()` | `cin.fail()` | Does `while (cin >> x)` run its body? |\n|---:|---|---:|---|---|---|\n";
    istringstream in(text);
    int x = -1;
    for (int attempt = 1; attempt <= 6; attempt++) {
        bool ok = bool(in >> x);
        cout << "| " << attempt << " | " << (ok ? "read a number" : "nothing to read") << " | " << x << " | "
             << (in.eof() ? "true" : "false") << " | " << (in.fail() ? "true" : "false") << " | " << (ok ? "yes" : "no, the loop ends") << " |\n";
        if (!ok) break;
    }
    cout << "\n";
}

int main() {
    table("4 9 2\n");
    table("4 9 2");
}

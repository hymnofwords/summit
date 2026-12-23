// LNG-03.05 Trace: cin >> leaves the line end, getline takes it.
#include <bits/stdc++.h>
using namespace std;

string show(const string& s) {
    string out;
    for (char c : s) out += c == ' ' ? "·" : c == '\n' ? "⏎" : string(1, c);
    return out.empty() ? "nothing" : "`" + out + "`";
}

int main() {
    const string text = "2\nRed Moon\nHome\n";
    for (bool fixed : {false, true}) {
        istringstream in(text);
        size_t at = 0;
        cout << (fixed ? "With `cin >> ws` after the number:\n\n" : "Number first, then `getline` straight away:\n\n");
        cout << "| Step | Characters used up | Result | Still on the roll |\n|---|---|---|---|\n";
        auto row = [&](const string& what, const string& result) {
            size_t now = in.tellg() < 0 ? text.size() : size_t(in.tellg());
            cout << "| `" << what << "` | " << show(text.substr(at, now - at)) << " | " << result << " | " << show(text.substr(now)) << " |\n";
            at = now;
        };
        int n; string s;
        in >> n;            row("cin >> n", "n = " + to_string(n));
        if (fixed) { in >> ws; row("cin >> ws", "no variable changes"); }
        getline(in, s);     row("getline(cin, s)", s.empty() ? "s is **empty**" : "s = " + show(s));
        getline(in, s);     row("getline(cin, s)", s.empty() ? "s is **empty**" : "s = " + show(s));
        cout << "\n";
    }
}

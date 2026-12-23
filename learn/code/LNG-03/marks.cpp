// LNG-03.02 Shows the characters that are normally invisible: a space as a dot, a line end as an arrow.
#include <bits/stdc++.h>
using namespace std;

void show(const string& label, const string& text) {
    string out;
    for (char c : text) out += c == ' ' ? "·" : c == '\n' ? "⏎" : c == '\t' ? "⇥" : string(1, c);
    cout << label << out << "\n";
}

int main() {
    auto build = [](int style) {
        ostringstream o;
        for (int i = 0; i < 4; i++) {
            int x = 10 + 15 * i;
            if (style == 1) o << x << ' ';
            if (style == 2) { if (i > 0) o << ' '; o << x; }
            if (style == 3) o << x << '\n';
            if (style == 4) o << x;
        }
        if (style <= 2) o << '\n';
        return o.str();
    };
    show("space after every number:   ", build(1));
    show("space between the numbers:  ", build(2));
    show("line end after each number: ", build(3));
    show("nothing in between:         ", build(4));
}

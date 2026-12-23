// LNG-03.01 Trace: what each >> skips, takes and leaves on the strip.
#include <bits/stdc++.h>
using namespace std;

string show(const string& s) {
    string out;
    for (char c : s) out += c == ' ' ? "·" : c == '\n' ? "⏎" : string(1, c);
    return out.empty() ? "nothing" : "`" + out + "`";
}

int main() {
    const string strip = "  12 7.5\nkiwi x9\n";
    istringstream in(strip);
    size_t at = 0;
    cout << "The strip at the start: " << show(strip) << "\n\n";
    cout << "| Read | Skipped first | Taken | Variable holds | Still on the strip |\n|---|---|---|---|---|\n";
    auto row = [&](const string& what, const string& value) {
        size_t now = in.tellg() < 0 ? strip.size() : size_t(in.tellg());
        size_t start = at;
        while (start < now && isspace((unsigned char)strip[start])) start++;
        cout << "| `" << what << "` | " << show(strip.substr(at, start - at)) << " | "
             << show(strip.substr(start, now - start)) << " | " << value << " | " << show(strip.substr(now)) << " |\n";
        at = now;
    };
    int n; double price; string fruit; char row1; int seat;
    in >> n;     row("cin >> n", "n = " + to_string(n));
    in >> price; { ostringstream o; o << price; row("cin >> price", "price = " + o.str()); }
    in >> fruit; row("cin >> fruit", "fruit = " + fruit);
    in >> row1;  row("cin >> letter", string("letter = ") + row1);
    in >> seat;  row("cin >> seat", "seat = " + to_string(seat));
}

// LNG-03.02 Trace: how often the output is handed over, with '\n' and with endl.
// A tiny output buffer with room for 16 characters that counts its handovers.
#include <bits/stdc++.h>
using namespace std;

struct Crate : streambuf {
    string crate; int trips = 0; size_t room = 16;
    void carry() { if (!crate.empty()) { crate.clear(); trips++; } }
    int overflow(int c) override { if (crate.size() == room) carry(); crate += char(c); return c; }
    int sync() override { carry(); return 0; }
};

int main() {
    Crate a, b;
    ostream slash(&a), withEndl(&b);
    const vector<string> lines = {"bread", "milk", "eggs", "apples", "rice", "tea"};
    cout << "| Line | Size with line end | `'\\n'`: in the crate | `'\\n'`: trips | `endl`: in the crate | `endl`: trips |\n|---|---:|---:|---:|---:|---:|\n";
    for (const string& s : lines) {
        slash << s << '\n';
        withEndl << s << endl;
        cout << "| " << s << " | " << s.size() + 1 << " | " << a.crate.size() << " | " << a.trips << " | " << b.crate.size() << " | " << b.trips << " |\n";
    }
    slash.flush(); withEndl.flush();
    cout << "| (program ends) | | " << a.crate.size() << " | " << a.trips << " | " << b.crate.size() << " | " << b.trips << " |\n";
}

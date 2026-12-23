// LNG-04.05 Trace: what is really stored for a few decimals.
#include <bits/stdc++.h>
using namespace std;

int main() {
    cout << "| In the code | Stored in a `double`, 25 places shown | Exact? |\n|---|---|---|\n";
    for (string s : {"0.5", "2.75", "0.1", "0.2", "0.7", "19.99"}) {
        string shown = format("{:.25f}", stod(s));
        string full = s + string(shown.size() - s.size(), '0');
        cout << "| " << s << " | " << shown << " | " << (shown == full ? "yes" : "no") << " |\n";
    }
}

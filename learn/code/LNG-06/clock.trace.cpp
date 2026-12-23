// LNG-06.04 Trace: 24-hour times converted to 12-hour times across midnight, noon and the edges.
#include <bits/stdc++.h>
using namespace std;
int main() {
    cout << "| 24-hour input | `h % 12` | `h12` | `h < 12`? | Printed |\n|---|---:|---:|---|---|\n";
    for (auto [h, m] : {pair{0, 0}, pair{0, 5}, pair{9, 10}, pair{11, 59}, pair{12, 0}, pair{12, 30}, pair{13, 7}, pair{23, 59}}) {
        int rem = h % 12;
        int h12 = rem == 0 ? 12 : rem;
        bool am = h < 12;
        string mm = (m < 10 ? "0" : "") + to_string(m);
        string in24 = to_string(h) + " " + to_string(m);
        cout << "| `" << in24 << "` | " << rem << " | " << h12 << " | " << (am ? "yes (AM)" : "no (PM)") << " | `" << h12 << ":" << mm << " " << (am ? "AM" : "PM") << "` |\n";
    }
}

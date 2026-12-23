#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    while (cin >> s) {
        bool changed = true;
        while (changed) {
            changed = false;
            for (string p : {"()", "[]", "{}"}) {
                size_t pos = s.find(p);
                if (pos != string::npos) { s.erase(pos, 2); changed = true; }
            }
        }
        cout << (s.empty() ? "yes" : "no") << "\n";
    }
}

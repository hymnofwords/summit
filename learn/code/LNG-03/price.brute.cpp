// Check with text only: put a dot before the last two digits.
#include <bits/stdc++.h>
using namespace std;
int main() {
    string s;
    while (cin >> s) {
        while (s.size() < 3) s = "0" + s;
        cout << s.substr(0, s.size() - 2) << "." << s.substr(s.size() - 2) << "\n";
    }
}

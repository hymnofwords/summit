// Slow check: read every character with get, which skips nothing.
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<string> lines(1); char c;
    while (cin.get(c)) { if (c == '\n') lines.emplace_back(); else lines.back() += c; }
    int n = stoi(lines[0]);
    for (int i = 1; i <= n; i++) {
        string s = lines[size_t(i)], squeezed;
        for (char ch : s) if (ch != ' ' || (!squeezed.empty() && squeezed.back() != ' ')) squeezed += ch;
        while (!squeezed.empty() && squeezed.back() == ' ') squeezed.pop_back();
        cout << (squeezed.empty() ? 0 : 1 + count(squeezed.begin(), squeezed.end(), ' ')) << " " << s.size() << "\n";
    }
}

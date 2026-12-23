#include <bits/stdc++.h>
using namespace std;
// Text cbaebabacd, pattern abc: the window of length 3 slides, and `wrong` counts letters with diff != 0.
int main() {
    string t = "cbaebabacd", p = "abc";
    int n = (int)t.size(), m = (int)p.size();
    vector<int> diff(26, 0);
    for (char ch : p) --diff[ch - 'a'];
    int wrong = 0;
    for (int x = 0; x < 26; ++x) wrong += diff[x] != 0;
    auto change = [&](char ch, int delta) { int x = ch - 'a'; if (diff[x]) --wrong; diff[x] += delta; if (diff[x]) ++wrong; };
    cout << "| r | letter in | letter out | window | letters with diff != 0 | anagram of abc? |\n|---:|:-:|:-:|---|---:|:-:|\n";
    int count = 0;
    for (int r = 0; r < n; ++r) {
        change(t[r], +1);
        string out = "-";
        if (r >= m) { change(t[r - m], -1); out = string(1, t[r - m]); }
        string win = r >= m - 1 ? t.substr(r - m + 1, m) : t.substr(0, r + 1) + "...";
        bool ok = r >= m - 1 && wrong == 0;
        count += ok;
        cout << "| " << r << " | " << t[r] << " | " << out << " | " << win << " | " << wrong << " | " << (r < m - 1 ? "(not full yet)" : ok ? "yes" : "no") << " |\n";
    }
    cout << "\nMatching windows: " << count << ".\n";
}

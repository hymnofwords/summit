#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// smallest rearrangement of s in which no two neighbours are equal, or "-1"
bool feasible(const array<int, 26>& count, int left, int last) {
    for (int c = 0; c < 26; ++c) {
        int room = c == last ? left / 2 : (left + 1) / 2;   // the last letter cannot start the rest
        if (count[c] > room) return false;
    }
    return true;
}
string mixed(const string& s) {
    array<int, 26> count{};
    for (char c : s) ++count[c - 'a'];
    int left = s.size(), last = -1;
    if (!feasible(count, left, last)) return "-1";
    string out;
    while (left > 0) {
        for (int c = 0; c < 26; ++c) {
            if (c == last || count[c] == 0) continue;
            --count[c];
            if (feasible(count, left - 1, c)) {
                out += char('a' + c);
                last = c;
                break;
            }
            ++count[c];                                     // would strand the rest: try the next letter
        }
        --left;
    }
    return out;
}
// [endregion]
int main() {
    string s;
    cin >> s;
    cout << mixed(s) << "\n";
}

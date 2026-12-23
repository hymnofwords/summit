#include <bits/stdc++.h>
using namespace std;
// Delete exactly 3 characters from 1432219 to get the smallest string.
int main() {
    string s = "1432219", keep;
    int k = 3;
    cout << "| next character | stack before | pops | stack after | deletions left |\n|---|---|---|---|---:|\n";
    for (char c : s) {
        string before = keep, popped;
        while (k > 0 && !keep.empty() && keep.back() > c) { popped += keep.back(); keep.pop_back(); --k; }
        keep.push_back(c);
        cout << "| " << c << " | " << (before.empty() ? "(empty)" : before) << " | " << (popped.empty() ? "-" : popped) << " | " << keep << " | " << k << " |\n";
    }
    string cut = keep.substr(0, keep.size() - k);
    cout << "\nNo deletions are left, so the answer is " << cut << ".\n";
}

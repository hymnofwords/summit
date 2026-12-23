#include <bits/stdc++.h>
using namespace std;
// String 1100111010, at most k = 2 zeros may be flipped: longest run of ones.
int main() {
    string s = "1100111010";
    int k = 2, zeros = 0, l = 0, best = 0;
    cout << "| r | s[r] | zeros in window | window [l..r] | length | best so far |\n|---:|:-:|---:|---|---:|---:|\n";
    for (int r = 0; r < (int)s.size(); ++r) {
        if (s[r] == '0') ++zeros;
        string note;
        while (zeros > k) { if (s[l] == '0') --zeros; ++l; note = " (shrunk)"; }
        best = max(best, r - l + 1);
        cout << "| " << r << " | " << s[r] << " | " << zeros << " | [" << l << ".." << r << "]" << note << " | " << r - l + 1 << " | " << best << " |\n";
    }
}

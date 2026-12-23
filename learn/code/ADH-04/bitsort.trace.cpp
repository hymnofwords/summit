#include <bits/stdc++.h>
using namespace std;
long long pairs(const string& s) { long long ones = 0, p = 0; for (char c : s) { if (c == '1') ++ones; else p += ones; } return p; }
int main() {
    string s = "11010";
    printf("start %s: pairs (a 1 somewhere before a 0) = %lld.\n\n| move | swap at | string after | pairs left |\n|---:|---|---|---:|\n", s.c_str(), pairs(s));
    int move = 0;
    for (bool changed = true; changed;) {
        changed = false;
        for (size_t i = 0; i + 1 < s.size(); ++i)
            if (s[i] == '1' && s[i + 1] == '0') {
                swap(s[i], s[i + 1]);
                printf("| %d | places %zu and %zu | %s | %lld |\n", ++move, i + 1, i + 2, s.c_str(), pairs(s));
                changed = true;
                break;
            }
    }
    printf("\n%d moves, and the pair count dropped by exactly one each time. No sequence can do better, because no single swap removes two pairs.\n", move);
}

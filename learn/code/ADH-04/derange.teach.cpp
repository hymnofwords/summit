// Smallest permutation with no fixed place, teaching version.
// Input: n. Output the lexicographically smallest permutation of 1..n in which no number stands at its own position
// (p_i is never i). Print -1 if there is none.
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
vector<int> smallestDerangement(int n) {
    if (n == 1) return {};                                   // the only permutation has a fixed place
    vector<int> p;
    int i = 1;
    while (n - i + 1 >= 4 || n - i + 1 == 2) {               // swap neighbours: 2 1 4 3 ...
        p.push_back(i + 1);
        p.push_back(i);
        i += 2;
    }
    if (i <= n) {                                            // three numbers left (n odd): rotate them, i+1 i+2 i
        p.push_back(i + 1);
        p.push_back(i + 2);
        p.push_back(i);
    }
    return p;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<int> p = smallestDerangement(n);
    if (p.empty()) { cout << "-1\n"; return 0; }
    for (size_t i = 0; i < p.size(); ++i) cout << p[i] << (i + 1 < p.size() ? ' ' : '\n');
}

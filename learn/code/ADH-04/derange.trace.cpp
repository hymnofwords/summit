#include <bits/stdc++.h>
using namespace std;
vector<int> build(int n) {
    vector<int> p;
    int i = 1;
    while (n - i + 1 >= 4 || n - i + 1 == 2) { p.push_back(i + 1); p.push_back(i); i += 2; }
    if (i <= n) { p.push_back(i + 1); p.push_back(i + 2); p.push_back(i); }
    return p;
}
int main() {
    printf("| n | smallest permutation with no number in its own place | how it is built |\n|---:|---|---|\n");
    for (int n = 2; n <= 9; ++n) {
        vector<int> p = build(n);
        string s;
        for (size_t i = 0; i < p.size(); ++i) s += to_string(p[i]) + (i + 1 < p.size() ? " " : "");
        printf("| %d | %s | %s |\n", n, s.c_str(), n % 2 == 0 ? "swapped pairs only" : (n == 3 ? "one rotation of three" : "swapped pairs, then a rotation of the last three"));
    }
    printf("\nn = 1 has no answer: the only permutation puts 1 in its own place.\n");
}

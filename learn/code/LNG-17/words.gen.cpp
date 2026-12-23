#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 42u);
    auto R = [&](long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng); };
    int n = (int)R(1, 12), len = (int)R(1, 3), k = (int)R(1, 3);
    cout << n << "\n";
    for (int i = 0; i < n; ++i) {
        string s;
        int l = (int)R(1, len);
        for (int j = 0; j < l; ++j) s += char('a' + R(0, k - 1));
        cout << s << (i + 1 < n ? " " : "\n");
    }
}

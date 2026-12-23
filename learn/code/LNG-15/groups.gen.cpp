#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 42u);
    auto R = [&](long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng); };
    int n = (int)R(1, 10);
    cout << n << "\n";
    while (n--) { string s(R(1, 4), 'a'); for (char& c : s) c = (char)('a' + R(0, 2)); cout << s << "\n"; }
}

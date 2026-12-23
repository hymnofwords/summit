#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 42u);
    auto R = [&](long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng); };
    int n = (int)R(1, 10);
    set<string> names;
    while ((int)names.size() < n) { string s(R(1, 3), 'a'); for (char& c : s) c = (char)('a' + R(0, 3)); names.insert(s); }
    vector<string> v(names.begin(), names.end());
    shuffle(v.begin(), v.end(), rng);
    cout << n << "\n";
    for (auto& s : v) cout << s << " " << R(0, 3) << " " << R(0, 4) << "\n";
}

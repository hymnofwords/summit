#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? strtoull(argv[1], nullptr, 10) : 1);
    auto pick = [&](ll lo, ll hi) { return (ll)(rng() % (unsigned long long)(hi - lo + 1)) + lo; };
    ll k = pick(1, 4);
    cout << k << "\n";
    for (int i = 0; i < k; ++i) cout << pick(1, 30) << " ";
    cout << "\n8\n";
    for (int i = 0; i < 8; ++i) cout << pick(0, 200) << " ";
    cout << "\n" << pick(1, 60) << " ";
    string d;
    for (char c = '0'; c <= '9'; ++c) if (pick(0, 3) == 0) d += c;
    cout << (d.empty() ? "7" : d) << "\n";
}

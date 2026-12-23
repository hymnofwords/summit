#include <bits/stdc++.h>
using namespace std;
constexpr auto squares = [] { array<int, 12> t{}; for (int i = 0; i < 12; ++i) t[i] = i * i; return t; }();
constexpr int PN = 60;
constexpr auto prime = [] {
    array<bool, PN> p{};
    for (int i = 2; i < PN; ++i) p[i] = true;
    for (int i = 2; i * i < PN; ++i) if (p[i]) for (int j = i * i; j < PN; j += i) p[j] = false;
    return p;
}();
constexpr long long fact(int n) { return n <= 1 ? 1 : n * fact(n - 1); }
int main() {
    cout << "Squares table, built while compiling: ";
    for (int x : squares) cout << x << ' ';
    cout << "\n\nPrimes below 60 from the compile-time sieve: ";
    for (int i = 0; i < PN; ++i) if (prime[i]) cout << i << ' ';
    cout << "\n\n| n | fact(n), computed by the compiler |\n|---:|---:|\n";
    constexpr long long f5 = fact(5), f10 = fact(10), f15 = fact(15), f20 = fact(20);
    cout << "| 5 | " << f5 << " |\n| 10 | " << f10 << " |\n| 15 | " << f15 << " |\n| 20 | " << f20 << " |\n";
}

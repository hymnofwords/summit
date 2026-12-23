#include <iostream>
using namespace std;

long long calls = 0;

long long powMod(long long a, long long e, long long m) {
    ++calls;
    if (e == 0) return 1 % m;
    long long half = powMod(a, e / 2, m);
    long long res = half * half % m;
    if (e % 2 == 1) res = res * (a % m) % m;
    return res;
}

int main() {
    cout << "| exponent e | calls, halving | calls, one multiplication per step |\n|---:|---:|---:|\n";
    for (long long e : {10LL, 1000LL, 1000000LL, 1000000000000LL, 1000000000000000000LL}) {
        calls = 0;
        powMod(3, e, 1000000007);
        cout << "| " << e << " | " << calls << " | " << e + 1 << " |\n";
    }
}

// LNG-06 inputs for calc: the five operators, small and large values of both signs, b = 0 often.
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    auto num = [&]() -> long long {
        long long v = rng() % 2 ? (long long)(rng() % 20) : (long long)(rng() % 1000000001);
        return rng() % 2 ? -v : v;
    };
    const char ops[] = "+-*/%";
    long long a = num(), b = rng() % 5 == 0 ? 0 : num();
    cout << a << " " << ops[rng() % 5] << " " << b << "\n";
}

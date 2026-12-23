#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int primes[] = {2, 3, 5, 7, 11, 13, 101};
    int n = R(0, 200);
    cout << n << " " << R(0, n + 2) << " " << primes[R(0, 6)] << "\n";
}

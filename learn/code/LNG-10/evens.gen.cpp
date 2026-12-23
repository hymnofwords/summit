// Random input for evens: 0 to 60 integers, spread over several lines, sometimes none at all.
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int n = rng() % 61;
    long long lim = rng() % 2 ? 1'000'000'000LL : 9;
    for (int i = 0; i < n; i++) {
        long long v = (long long)(rng() % (2 * lim + 1)) - lim;
        cout << v << (rng() % 5 == 0 ? '\n' : ' ');
    }
    cout << "\n";
}

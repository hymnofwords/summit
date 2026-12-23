#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    auto upTo = [&](long long hi) { return (long long)(rng() % (unsigned long long)hi) + 1; };
    int t = rng() % 5 + 1; cout << t << "\n";
    while (t--) {
        long long a = upTo(rng() % 2 ? 10 : 1'000'000'000), d = upTo(rng() % 2 ? 10 : 1'000'000'000) - 1, goal;
        if (rng() % 2) { long long n = upTo(3000); goal = n * a + n * (n - 1) / 2 * d + (long long)(rng() % 3) - 1; goal = max(goal, 1LL); }
        else goal = upTo(1'000'000'000'000'000'000);
        cout << a << " " << d << " " << goal << "\n";
    }
}

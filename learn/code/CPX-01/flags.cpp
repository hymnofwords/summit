#include <bits/stdc++.h>
using namespace std;
using Clock = chrono::steady_clock;
static double since(Clock::time_point t) { return chrono::duration<double>(Clock::now() - t).count(); }
static volatile long long sink;

int main() {
    mt19937 rng(4);
    const int N = 2000000;
    vector<int> a(N);
    for (int& x : a) x = (int)rng();
    auto t = Clock::now();
    sort(a.begin(), a.end());
    double sortSeconds = since(t);
    t = Clock::now();
    long long total = 0;
    for (int pass = 0; pass < 20; ++pass)
        for (int i = 0; i < N; ++i) total += a[i] & pass;
    sink = total;
    double loopSeconds = since(t);
    cout << "sort of " << N << " numbers:        " << fixed << setprecision(3) << sortSeconds << " s\n";
    cout << "20 passes over the vector:     " << loopSeconds << " s\n";
}

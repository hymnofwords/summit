#include <bits/stdc++.h>
using namespace std;
using Clock = chrono::steady_clock;
static double since(Clock::time_point t) { return chrono::duration<double>(Clock::now() - t).count(); }

int main() {
    mt19937 rng(5);
    cout << "Each row doubles n. Times are wall-clock seconds on this machine.\n\n";
    cout << left << setw(26) << "work" << right << setw(12) << "n" << setw(12) << "seconds" << setw(14) << "x previous" << "\n";
    auto report = [&](const char* name, long long n0, auto work) {
        double prev = 0;
        for (int k = 0; k < 4; ++k) {
            long long n = n0 << k;
            double t = work(n);
            cout << left << setw(26) << (k == 0 ? name : "") << right << setw(12) << n << setw(12) << fixed << setprecision(3) << t;
            if (k > 0) cout << setw(13) << setprecision(1) << t / prev << "x";
            cout << "\n";
            prev = t;
        }
        cout << "\n";
    };
    long long sink = 0;
    report("one pass: add them up", 10000000, [&](long long n) {
        vector<int> a(n);
        for (int& x : a) x = (int)(rng() & 1023);
        auto t = Clock::now();
        long long sum = 0;
        for (int x : a) sum += x ^ (sum & 7);
        double s = since(t);
        sink += sum;
        return s;
    });
    report("sort", 500000, [&](long long n) {
        vector<int> a(n);
        for (int& x : a) x = (int)rng();
        auto t = Clock::now();
        sort(a.begin(), a.end());
        double s = since(t);
        sink += a[n / 2];
        return s;
    });
    report("all pairs", 4000, [&](long long n) {
        vector<int> a(n);
        for (int& x : a) x = (int)(rng() & 1023);
        auto t = Clock::now();
        long long count = 0;
        for (long long i = 0; i < n; ++i)
            for (long long j = i + 1; j < n; ++j) count += ((a[i] + a[j]) % 7 == 0);
        double s = since(t);
        sink += count;
        return s;
    });
    cout << "(checksum " << sink % 1000 << ")\n";
}

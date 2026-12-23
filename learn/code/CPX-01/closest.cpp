#include <bits/stdc++.h>
using namespace std;
using Clock = chrono::steady_clock;
static double since(Clock::time_point t) { return chrono::duration<double>(Clock::now() - t).count(); }
long long gapPairs(const vector<long long>& a) {
    long long best = LLONG_MAX;
    for (size_t i = 0; i < a.size(); ++i)
        for (size_t j = i + 1; j < a.size(); ++j) best = min(best, llabs(a[i] - a[j]));
    return best;
}
long long gapSorted(vector<long long> a) {
    sort(a.begin(), a.end());
    long long best = LLONG_MAX;
    for (size_t i = 1; i < a.size(); ++i) best = min(best, a[i] - a[i - 1]);
    return best;
}
int main() {
    mt19937_64 rng(3);
    cout << "Smallest gap between two numbers (random values up to 10^15)\n\n";
    cout << setw(10) << "n" << setw(24) << "all pairs (s)" << setw(18) << "sort first (s)" << setw(14) << "same answer" << "\n";
    double seconds40k = 0;                                   // measured below, used to predict the bigger rows
    for (int n : {1000, 10000, 40000, 100000, 1000000}) {
        vector<long long> a(n);
        for (auto& x : a) x = (long long)(rng() % 1000000000000000ULL);
        auto t = Clock::now();
        long long viaSort = gapSorted(a);
        double sortSeconds = since(t);
        cout << setw(10) << n;
        if (n <= 40000) {
            t = Clock::now();
            long long viaPairs = gapPairs(a);
            double pairSeconds = since(t);
            if (n == 40000) seconds40k = pairSeconds;
            cout << setw(24) << fixed << setprecision(3) << pairSeconds << setw(18) << sortSeconds << setw(14) << (viaPairs == viaSort ? "yes" : "NO");
        } else {
            double guess = seconds40k * ((double)n / 40000) * ((double)n / 40000);
            cout << setw(24) << ("about " + to_string((int)guess) + " (predicted)") << setw(18) << fixed << setprecision(3) << sortSeconds << setw(14) << "-";
        }
        cout << "\n";
    }
}

#include <bits/stdc++.h>
using namespace std;
using Clock = chrono::steady_clock;
static double since(Clock::time_point t) { return chrono::duration<double>(Clock::now() - t).count(); }
static volatile long long sink;

long long sumByValue(vector<int> v) { return v.empty() ? 0 : v[0]; }          // takes a copy of the whole vector
long long sumByRef(const vector<int>& v) { return v.empty() ? 0 : v[0]; }     // takes a reference

int main() {
    mt19937 rng(21);
    cout << left << setw(54) << "variant" << right << setw(12) << "seconds" << "\n";
    {   // 1. the cost of a remainder: unknown modulus, constant modulus, mask
        const long long N = 100000000;
        unsigned long long m = 1000000007ULL + 2 * (rng() & 1);          // 10^9 + 7 or 10^9 + 9: unknown to the compiler
        auto t = Clock::now();
        unsigned long long x = 1;
        for (long long i = 0; i < N; ++i) x = (x * 31 + (unsigned long long)i) % m;
        sink = (long long)x;
        cout << left << setw(54) << "x = (x * 31 + i) % m     (m known only at run time)" << right << setw(12) << fixed << setprecision(3) << since(t) << "\n";
        t = Clock::now();
        x = 1;
        for (long long i = 0; i < N; ++i) x = (x * 31 + (unsigned long long)i) % 1000000007ULL;
        sink = (long long)x;
        cout << left << setw(54) << "x = (x * 31 + i) % 1000000007   (a constant)" << right << setw(12) << since(t) << "\n";
        t = Clock::now();
        x = 1;
        for (long long i = 0; i < N; ++i) x = (x * 31 + (unsigned long long)i) & 1048575ULL;
        sink = (long long)x;
        cout << left << setw(54) << "x = (x * 31 + i) & 1048575   (a mask)" << right << setw(12) << since(t) << "\n";
    }
    {   // 2. dividing by 2 and shifting: the compiler already knows
        const long long N = 400000000;
        auto t = Clock::now();
        unsigned long long x = 88172645463325252ULL, acc = 0;
        for (long long i = 0; i < N; ++i) { x ^= x << 7; x ^= x >> 9; acc += x / 2; }
        sink = (long long)acc;
        cout << left << setw(54) << "x / 2" << right << setw(12) << since(t) << "\n";
        t = Clock::now();
        x = 88172645463325252ULL; acc = 0;
        for (long long i = 0; i < N; ++i) { x ^= x << 7; x ^= x >> 9; acc += x >> 1; }
        sink = (long long)acc;
        cout << left << setw(54) << "x >> 1" << right << setw(12) << since(t) << "\n";
    }
    {   // 3. passing a vector by value or by reference, 20000 calls
        vector<int> big(100000, 1);
        auto t = Clock::now();
        long long s = 0;
        for (int i = 0; i < 20000; ++i) s += sumByValue(big);
        sink = s;
        cout << left << setw(54) << "pass a 100000-element vector by value, 20000 calls" << right << setw(12) << since(t) << "\n";
        t = Clock::now();
        s = 0;
        for (int i = 0; i < 20000; ++i) s += sumByRef(big);
        sink = s;
        cout << left << setw(54) << "pass it by const reference, 20000 calls" << right << setw(12) << since(t) << "\n";
    }
    {   // 4. writing 300000 lines to a file: endl flushes every line, "\n" does not
        const int N = 300000;
        double withEndl, withNewline;
        {
            ofstream out("lines.tmp");
            auto t = Clock::now();
            for (int i = 0; i < N; ++i) out << i << endl;
            withEndl = since(t);
        }
        {
            ofstream out("lines.tmp");
            auto t = Clock::now();
            for (int i = 0; i < N; ++i) out << i << '\n';
            withNewline = since(t);
        }
        remove("lines.tmp");
        cout << left << setw(54) << "write 300000 lines with endl" << right << setw(12) << fixed << setprecision(3) << withEndl << "\n";
        cout << left << setw(54) << "write 300000 lines with '\\n'" << right << setw(12) << withNewline << "\n";
    }
}

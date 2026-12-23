// Prints the trace for SRC-03.05: one-sided search for the first square >= 50 in a long list of squares.
#include <iostream>
#include <vector>
int main() {
    std::vector<long long> a;
    for (long long i = 1; i <= 1000000; i++) a.push_back(i * i);   // 1, 4, 9, ..., a long list
    long long x = 50;
    int looks = 0;
    std::cout << "| Look | Phase | Index asked | Value | ≥ " << x << "? | Markers afterwards |\n|---:|---|---:|---:|---|---|\n";
    auto ask = [&](const char* phase, long long i) {
        bool yes = a[i] >= x;
        std::cout << "| " << ++looks << " | " << phase << " | " << i << " | " << a[i] << " | " << (yes ? "yes" : "no") << " | ";
        return yes;
    };
    long long lo = 0, hi = 1;
    if (ask("start", 0)) { std::cout << "answer 0 |\n"; return 0; }
    std::cout << "lo = 0 |\n";
    while (!ask("gallop", hi)) { lo = hi; hi *= 2; std::cout << "lo = " << lo << ", next try " << hi << " |\n"; }
    std::cout << "lo = " << lo << ", hi = " << hi << " |\n";
    while (hi - lo > 1) {
        long long mid = lo + (hi - lo) / 2;
        if (ask("template", mid)) hi = mid; else lo = mid;
        std::cout << "lo = " << lo << ", hi = " << hi << " |\n";
    }
    std::cout << "\nAnswer: index " << hi << " (value " << a[hi] << "), after " << looks << " looks, in a list of " << a.size() << " values.\n";
}

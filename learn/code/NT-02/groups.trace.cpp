#include <bits/stdc++.h>
using namespace std;
// Distinct gcds of a[l..r] for every right end r, with the number of left ends: array 12 18 6 5 10.
int main() {
    vector<long long> a = {12, 18, 6, 5, 10};
    vector<pair<long long, long long>> groups;
    printf("| r | a[r] | groups (gcd x number of left ends) | subarrays ending at r with gcd above 1 |\n|---:|---:|---|---:|\n");
    long long total = 0;
    for (size_t r = 0; r < a.size(); ++r) {
        vector<pair<long long, long long>> next;
        for (auto [g, c] : groups) {
            long long h = gcd(g, a[r]);
            if (!next.empty() && next.back().first == h) next.back().second += c; else next.push_back({h, c});
        }
        if (!next.empty() && next.back().first == a[r]) next.back().second += 1; else next.push_back({a[r], 1});
        groups = next;
        string text;
        long long good = 0;
        for (auto [g, c] : groups) { text += (text.empty() ? "" : ", ") + to_string(g) + " x " + to_string(c); if (g > 1) good += c; }
        total += good;
        printf("| %zu | %lld | %s | %lld |\n", r, a[r], text.c_str(), good);
    }
    printf("\nTotal subarrays with gcd above 1: %lld.\n", total);
}

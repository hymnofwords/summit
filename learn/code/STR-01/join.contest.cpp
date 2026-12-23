#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<string> parts(n);
    for (auto& p : parts) cin >> p;
    for (int i = 1; i < n; ++i)                    // insertion sort with the same pairwise rule
        for (int j = i; j > 0 && parts[j] + parts[j - 1] < parts[j - 1] + parts[j]; --j) swap(parts[j], parts[j - 1]);
    string result;
    for (auto& p : parts) result += p;
    puts(result.c_str());
}

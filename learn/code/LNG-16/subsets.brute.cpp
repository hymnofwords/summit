#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long s;
    cin >> n >> s;
    map<long long, int> ways{{0, 1}};          // sum -> number of subsets so far
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        map<long long, int> next = ways;
        for (auto [sum, c] : ways) next[sum + x] += c;
        ways = next;
    }
    cout << (ways.count(s) ? ways[s] : 0) << "\n";
}

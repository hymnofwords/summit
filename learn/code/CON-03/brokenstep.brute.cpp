#include <bits/stdc++.h>
using namespace std;
using Big = __int128;

int main() {
    long long limit, start;
    int q;
    cin >> limit >> start >> q;
    vector<pair<char, long long>> ops(q);
    for (auto& o : ops) cin >> o.first >> o.second;
    Big value = start;
    int answer = 0;
    for (int i = 0; i < q && answer == 0; ++i) {                      // keeps going until the first broken step
        if (ops[i].first == '+') value = value + ops[i].second;
        if (ops[i].first == '-') value = value - ops[i].second;
        if (ops[i].first == '*') value = value * ops[i].second;
        if (value < 0 || value > (Big)limit) answer = i + 1;
    }
    cout << answer << "\n";
}

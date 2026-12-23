// The largest of n hidden values, asking only "is value i greater than y?".
#include <bits/stdc++.h>
#include "judge.h"
#include "record.hpp"
using namespace std;
// [region solve]
void solve(istream& in, ostream& out) {
    int n, limit;
    in >> n >> limit;
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    mt19937 rng(static_cast<unsigned>(chrono::steady_clock::now().time_since_epoch().count()));
    shuffle(order.begin(), order.end(), rng);                // the hidden data cannot know this order
    const int best = findMaximum(limit, order, [&](int i, int y) {
        out << "? " << i + 1 << " " << y << endl;
        string reply;
        in >> reply;
        return reply == "yes";
    });
    out << "! " << best << endl;
}
// [endregion]

int main() {
    int n, limit;
    cin >> n >> limit;
    vector<int> a(n);
    for (int& v : a) cin >> v;
    long long asked = 0;
    string answer;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '!') { answer = line.substr(2); return {}; }
        int i, y;
        sscanf(line.c_str() + 2, "%d %d", &i, &y);
        ++asked;
        return {a[i - 1] > y ? "yes" : "no"};
    });
    judge.send(to_string(n) + " " + to_string(limit));
    solve(judge.in, judge.out);
    int bits = 0;
    while ((1LL << bits) <= limit) ++bits;
    cout << answer << (!judge.starved && asked <= n * (1LL + bits) ? " ok" : " over") << "\n";
}

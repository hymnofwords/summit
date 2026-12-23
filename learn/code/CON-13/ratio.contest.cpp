#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// all problems will be solved; problem i is worth value - decay * (finishing minute). Best total score
struct Problem { ll value, decay, time; };
ll bestScore(vector<Problem> p) {
    sort(p.begin(), p.end(), [](const Problem& a, const Problem& b) {
        return a.time * b.decay < b.time * a.decay;   // a first loses less than b first
    });
    ll now = 0, total = 0;
    for (auto& q : p) {
        now += q.time;
        total += q.value - q.decay * now;
    }
    return total;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<Problem> p(n);
    for (auto& q : p) cin >> q.value >> q.decay >> q.time;
    cout << bestScore(p) << "\n";
}

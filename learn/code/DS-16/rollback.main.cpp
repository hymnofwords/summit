#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region runs]
// a set of values that only grows; knows its longest run of consecutive values, and can step back
struct Runs {
    vector<int> length;                               // at the two ends of a run: its length
    vector<pair<int, int>> log;                       // (cell, old content)
    int best = 0;
    explicit Runs(int values) : length(values + 2, 0) {}
    void write(int cell, int value) { log.push_back({cell, length[cell]}), length[cell] = value; }
    void add(int v) {
        if (length[v]) return;                        // already present
        int l = length[v - 1], r = length[v + 1], total = l + 1 + r;
        write(v, total);
        write(v - l, total);
        write(v + r, total);
        best = max(best, total);
    }
    void undo(size_t size, int oldBest) {
        while (log.size() > size) length[log.back().first] = log.back().second, log.pop_back();
        best = oldBest;
    }
};
// [endregion]
// [region driver]
// for each question [l, r]: the longest run of consecutive values inside a[l..r]; values are 1..n
vector<int> solve(const vector<int>& a, const vector<pair<int, int>>& ask) {
    int n = (int)a.size(), block = max(1, (int)(n / sqrt(max<size_t>(1, ask.size()))));
    vector<int> order(ask.size()), answer(ask.size());
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int x, int y) {
        int bx = ask[x].first / block, by = ask[y].first / block;
        return bx != by ? bx < by : ask[x].second < ask[y].second;   // never zigzag: right ends must rise
    });
    for (size_t i = 0; i < order.size();) {
        int b = ask[order[i]].first / block, border = min(n, (b + 1) * block);
        Runs window(n);                               // fresh for every block of left ends
        int right = border;                           // the window holds [border, right)
        for (; i < order.size() && ask[order[i]].first / block == b; ++i) {
            auto [l, r] = ask[order[i]];
            while (right <= r) window.add(a[right++]);   // these stay
            size_t size = window.log.size();
            int oldBest = window.best;
            for (int j = min(border - 1, r); j >= l; --j) window.add(a[j]);   // these are a visit
            answer[order[i]] = window.best;
            window.undo(size, oldBest);
        }
    }
    return answer;
}
// [endregion]
int main() {
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    vector<pair<int, int>> ask(q);
    for (auto& [l, r] : ask) cin >> l >> r;
    for (int x : solve(a, ask)) cout << x << " ";
    cout << "\n";
}

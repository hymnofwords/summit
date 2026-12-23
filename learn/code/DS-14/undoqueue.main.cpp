#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region parity]
struct Edge { int a, b; };
// two-colouring of a graph; edges are added, and the newest one can be undone
struct Colouring {
    vector<int> up, size, flip, log;                  // flip[v]: v and up[v] have different colours
    int bad = 0;                                      // edges that close an odd cycle
    Colouring(int n) : up(n), size(n, 1), flip(n, 0) { iota(up.begin(), up.end(), 0); }
    pair<int, int> find(int v) const {
        int colour = 0;
        while (up[v] != v) colour ^= flip[v], v = up[v];
        return {v, colour};
    }
    void apply(const Edge& e) {
        auto [a, ca] = find(e.a);
        auto [b, cb] = find(e.b);
        if (a == b) {
            int wrong = ca == cb;
            bad += wrong, log.push_back(-1 - wrong);  // -1: nothing happened, -2: one more bad edge
            return;
        }
        if (size[a] > size[b]) swap(a, b);
        up[a] = b, size[b] += size[a], flip[a] = ca ^ cb ^ 1;
        log.push_back(a);
    }
    void undo() {
        int a = log.back();
        log.pop_back();
        if (a < 0) bad -= a == -2;
        else size[up[a]] -= size[a], up[a] = a, flip[a] = 0;
    }
};
// [endregion]
// [region queue]
// turns "undo the newest" into "remove the oldest"
template <class Structure, class Update>
struct UndoQueue {
    Structure& s;
    vector<pair<Update, bool>> pile;                  // true: ready, the oldest ready one lies highest
    int ready = 0;
    void put(const pair<Update, bool>& x) { s.apply(x.first), pile.push_back(x), ready += x.second; }
    pair<Update, bool> take() {
        auto x = pile.back();
        s.undo(), pile.pop_back(), ready -= x.second;
        return x;
    }
    void push(const Update& u) { put({u, false}); }
    void pop() {                                      // removes the oldest update
        if (ready == 0) {                             // turn the whole pile over
            vector<pair<Update, bool>> all;
            while (!pile.empty()) all.push_back(take());
            for (auto& x : all) put({x.first, true});
        } else if (!pile.back().second) {
            vector<pair<Update, bool>> fresh, old;    // taken from the top, newest first
            do {
                auto x = take();
                (x.second ? old : fresh).push_back(x);
            } while (ready > 0 && old.size() < fresh.size());
            for (int i = (int)fresh.size() - 1; i >= 0; --i) put(fresh[i]);
            for (int i = (int)old.size() - 1; i >= 0; --i) put(old[i]);
        }
        take();
    }
};
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    // [region window]
    // for each right end: the smallest left end so that the edges left..right have no odd cycle
    Colouring colouring(n);
    UndoQueue<Colouring, Edge> window{colouring, {}};
    int left = 0;
    for (int right = 0; right < m; ++right) {
        Edge e;
        cin >> e.a >> e.b;
        window.push(e);
        while (colouring.bad > 0) window.pop(), ++left;
        cout << left << " ";
    }
    // [endregion]
    cout << "\n";
}

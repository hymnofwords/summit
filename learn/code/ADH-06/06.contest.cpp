#include <bits/stdc++.h>
using namespace std;

// [region solve]
// O(n + answer). The count alone is the sum of the rises: no list needed.
vector<pair<int, int>> strokes(const vector<int>& h) {
    vector<pair<int, int>> out;
    stack<int> open;
    for (int i = 0, prev = 0; i <= ssize(h); ++i) {
        int cur = i < ssize(h) ? h[i] : 0;
        for (int k = prev; k < cur; ++k) open.push(i);
        for (int k = cur; k < prev; ++k) out.push_back({open.top(), i - 1}), open.pop();
        prev = cur;
    }
    return out;
}
// [endregion]

#ifndef NO_MAIN
int main() {
    int n;
    cin >> n;
    vector<int> h(n);
    for (int& x : h) cin >> x;
    auto out = strokes(h);
    printf("%zu\n", out.size());
    for (auto [l, r] : out) printf("%d %d\n", l + 1, r + 1);
}
#endif

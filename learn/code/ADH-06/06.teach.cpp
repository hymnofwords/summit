#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

// [region solve]
// Each stroke (l, r) raises columns l..r by one; columns numbered from 0.
vector<pair<int, int>> strokes(const vector<int>& height) {
    vector<pair<int, int>> done;
    vector<int> open;                                  // left ends of unfinished strokes
    int n = static_cast<int>(height.size());
    for (int i = 0; i <= n; ++i) {
        int here = i < n ? height[i] : 0;              // a pretend empty column at the end
        while (static_cast<int>(open.size()) < here) open.push_back(i);   // the wall rose
        while (static_cast<int>(open.size()) > here) {                    // the wall fell
            done.push_back({open.back(), i - 1});
            open.pop_back();
        }
    }
    return done;
}
// [endregion]

#ifndef NO_MAIN
// [region main]
int main() {
    int n;
    cin >> n;
    vector<int> height(n);
    for (int& h : height) cin >> h;
    vector<pair<int, int>> done = strokes(height);
    cout << done.size() << '\n';
    for (auto [l, r] : done) cout << l + 1 << ' ' << r + 1 << '\n';
}
// [endregion]
#endif

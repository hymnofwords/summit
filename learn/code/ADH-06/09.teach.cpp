#include <algorithm>
#include <iostream>
#include <set>
#include <utility>
#include <vector>
using namespace std;

// [region solve]
// Is there a vertical line that reflects the set of points onto itself?
// Prints YES and twice the x position of the line, or NO.
int main() {
    int n;
    cin >> n;
    set<pair<long long, long long>> points;
    for (int i = 0; i < n; ++i) {
        long long x, y;
        cin >> x >> y;
        points.insert({x, y});
    }
    // The leftmost point must be the mirror image of the rightmost one.
    long long low = points.begin()->first;
    long long high = points.rbegin()->first;
    long long twice = low + high;                    // 2 * axis, so no fractions
    for (auto [x, y] : points) {
        if (!points.count({twice - x, y})) {         // the partner is missing
            cout << "NO\n";
            return 0;
        }
    }
    cout << "YES " << twice << '\n';
}
// [endregion]

// Binary search on the slope: ask two neighbours and learn which side the peak is on.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region solve]
void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    map<int, long long> known;                               // never pay twice for the same question
    auto height = [&](int i) {
        if (!known.count(i)) {
            out << "? " << i << endl;
            in >> known[i];
        }
        return known[i];
    };
    int lo = 1, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;                        // mid < hi, so mid + 1 is a real place
        if (height(mid) < height(mid + 1)) lo = mid + 1;     // uphill: the peak is to the right
        else hi = mid;                                       // downhill: the peak is mid or to the left
    }
    out << "! " << lo << endl;
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<long long> h(n);
    for (auto& x : h) cin >> x;                              // hidden heights, >= 0, strictly up then strictly down
    int reported = -1, asked = 0;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') {
            int i = stoi(line.substr(2));
            ++asked;
            if (i < 1 || i > n) return {"-1"};
            return {to_string(h[i - 1])};
        }
        reported = stoi(line.substr(2));
        return {};
    });
    judge.send(to_string(n));
    solve(judge.in, judge.out);
    int limit = 0;
    for (int len = n; len > 1; len = (len + 1) / 2) limit += 2;
    if (judge.starved || asked > limit) return 1;
    cout << reported << "\n";
}

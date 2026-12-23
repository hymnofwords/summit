#include <bits/stdc++.h>
using namespace std;
// Cover the road [0, 10] with the fewest of six intervals. Each round: among intervals starting at or before the reach, take the one that ends farthest.
int main() {
    int L = 10;
    vector<pair<int, int>> iv = {{0, 3}, {2, 5}, {1, 4}, {4, 8}, {7, 10}, {6, 7}};
    sort(iv.begin(), iv.end());
    cout << "Road 0 to 10. Intervals sorted by left end: ";
    for (auto [l, r] : iv) cout << "[" << l << "," << r << "] ";
    cout << "\n\n| round | covered so far | intervals starting at or before it | farthest end | pick | covered after |\n|---:|---:|---|---:|---|---:|\n";
    int i = 0, round = 0, reach = 0;
    while (reach < L) {
        int best = -1, bl = 0;
        string seen;
        int from = i;
        while (i < (int)iv.size() && iv[i].first <= reach) { if (iv[i].second > best) { best = iv[i].second; bl = iv[i].first; } ++i; }
        for (int j = from; j < i; ++j) seen += "[" + to_string(iv[j].first) + "," + to_string(iv[j].second) + "] ";
        ++round;
        cout << "| " << round << " | " << (round == 1 ? "nothing yet (need point 0)" : "up to " + to_string(reach)) << " | " << (seen.empty() ? string("none new") : seen) << " | " << best << " | [" << bl << "," << best << "] | up to " << best << " |\n";
        reach = best;
    }
    cout << "\nThe road is covered with " << round << " intervals.\n";
}

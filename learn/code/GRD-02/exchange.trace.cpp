#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// Start from a bad order and keep swapping a neighbouring pair that is in the wrong due-date order (an inversion). Neither the number of
// inversions nor the largest lateness ever goes up.
int main() {
    vector<pair<ll, ll>> jobs = {{4, 9}, {1, 9}, {3, 6}, {2, 8}};
    string names = "DCAB";
    auto worst = [&]() { ll c = 0, w = 0; for (auto [t, d] : jobs) { c += t; w = max(w, max(0LL, c - d)); } return w; };
    auto inv = [&]() { int k = 0; for (size_t i = 0; i < jobs.size(); ++i) for (size_t j = i + 1; j < jobs.size(); ++j) k += jobs[i].second > jobs[j].second; return k; };
    cout << "| step | order | swapped | inversions | largest lateness |\n|---:|---|---|---:|---:|\n";
    int step = 0;
    cout << "| 0 | " << names << " | - | " << inv() << " | " << worst() << " |\n";
    bool again = true;
    while (again) {
        again = false;
        for (size_t i = 0; i + 1 < jobs.size(); ++i)
            if (jobs[i].second > jobs[i + 1].second) {
                string pair_ = string(1, names[i]) + string(1, names[i + 1]);
                swap(jobs[i], jobs[i + 1]);
                swap(names[i], names[i + 1]);
                ++step;
                cout << "| " << step << " | " << names << " | " << pair_ << " | " << inv() << " | " << worst() << " |\n";
                again = true;
                break;
            }
    }
}

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// Johnson's rule on five jobs (a on machine A, then b on machine B).
int main() {
    vector<pair<ll, ll>> jobs = {{4, 5}, {4, 1}, {10, 4}, {6, 10}, {2, 3}};
    string names = "ABCDE";
    vector<int> front, back;
    for (int i = 0; i < 5; ++i) (jobs[i].first <= jobs[i].second ? front : back).push_back(i);
    sort(front.begin(), front.end(), [&](int x, int y) { return jobs[x].first < jobs[y].first; });
    sort(back.begin(), back.end(), [&](int x, int y) { return jobs[x].second > jobs[y].second; });
    cout << "Jobs with a <= b: ";
    for (int i : front) cout << names[i] << " ";
    cout << "(by a, smallest first). Jobs with a > b: ";
    for (int i : back) cout << names[i] << " ";
    cout << "(by b, largest first).\n\n| job | a | b | A finishes it at | B starts it at | B finishes it at |\n|---|---:|---:|---:|---:|---:|\n";
    ll ta = 0, tb = 0;
    vector<int> order = front;
    order.insert(order.end(), back.begin(), back.end());
    for (int i : order) {
        ta += jobs[i].first;
        ll start = max(tb, ta);
        tb = start + jobs[i].second;
        cout << "| " << names[i] << " | " << jobs[i].first << " | " << jobs[i].second << " | " << ta << " | " << start << " | " << tb << " |\n";
    }
    cout << "\nAll jobs are out of machine B at time " << tb << ".\n";
}

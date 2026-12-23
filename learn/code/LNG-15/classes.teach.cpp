#include <bits/stdc++.h>
using namespace std;

struct Entry { string name; int grade, points; };

int main() {
    int n;
    cin >> n;
    vector<Entry> v(n);
    for (Entry& e : v) cin >> e.name >> e.grade >> e.points;
    stable_sort(v.begin(), v.end(), [](const Entry& a, const Entry& b) { return a.points > b.points; });
    stable_sort(v.begin(), v.end(), [](const Entry& a, const Entry& b) { return a.grade < b.grade; });
    for (const Entry& e : v) cout << e.name << "\n";
}

// groups: n records "class grade name". Print them ordered by class (smallest first), then by grade (largest first).
// Records that tie on both keys must stay in their input order.
#include <bits/stdc++.h>
using namespace std;

// [region solve]
struct Rec {
    int cls, grade;
    string name;
};

// Two passes. A stable sort keeps the order of equal keys, so sorting by the LESS important key first and the MORE important key last
// leaves the records ordered by the important key, with ties still in the order of the first pass.
void sortRecords(vector<Rec>& v) {
    stable_sort(v.begin(), v.end(), [](const Rec& a, const Rec& b) { return a.grade > b.grade; });   // pass 1: grade, largest first
    stable_sort(v.begin(), v.end(), [](const Rec& a, const Rec& b) { return a.cls < b.cls; });       // pass 2: class, smallest first
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<Rec> v(n);
    for (auto& r : v) cin >> r.cls >> r.grade >> r.name;
    sortRecords(v);
    for (const auto& r : v) cout << r.cls << ' ' << r.grade << ' ' << r.name << '\n';
}

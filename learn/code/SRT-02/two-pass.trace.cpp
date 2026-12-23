#include <bits/stdc++.h>
using namespace std;
// Order by class (small first), then grade (large first), ties in input order, with two stable passes: grade first, class last.
struct Rec { int cls, grade; string name; };
string show(const vector<Rec>& v) { string s; for (auto& r : v) s += "c" + to_string(r.cls) + "/g" + to_string(r.grade) + "/" + r.name + " "; return s; }
int main() {
    vector<Rec> v = {{2, 7, "r1"}, {1, 5, "r2"}, {2, 9, "r3"}, {1, 5, "r4"}, {1, 8, "r5"}, {2, 7, "r6"}};
    cout << "| step | order after the step |\n|---|---|\n| input | " << show(v) << "|\n";
    stable_sort(v.begin(), v.end(), [](const Rec& a, const Rec& b) { return a.grade > b.grade; });
    cout << "| pass 1: grade, largest first | " << show(v) << "|\n";
    stable_sort(v.begin(), v.end(), [](const Rec& a, const Rec& b) { return a.cls < b.cls; });
    cout << "| pass 2: class, smallest first | " << show(v) << "|\n";
}

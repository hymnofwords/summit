#include <bits/stdc++.h>
using namespace std;
// The same six records sorted three ways. Tags show which equal-key record came first in the input.
struct Row { int key; char tag; };
string show(const vector<Row>& v) { string s; for (auto& r : v) { s += to_string(r.key); s += r.tag; s += ' '; } return s; }
int main() {
    vector<Row> v = {{2, 'a'}, {2, 'b'}, {1, 'c'}, {2, 'd'}, {1, 'e'}, {2, 'f'}};
    cout << "| method | result (key and tag) | equal keys keep their order? |\n|---|---|---|\n";
    cout << "| input | " << show(v) << "| |\n";
    vector<Row> sel = v;                                        // selection sort: swap the minimum into place
    for (size_t i = 0; i < sel.size(); ++i) {
        size_t m = i;
        for (size_t j = i + 1; j < sel.size(); ++j) if (sel[j].key < sel[m].key) m = j;
        swap(sel[i], sel[m]);
    }
    auto sameOrder = [](const vector<Row>& r) {
        for (size_t i = 0; i + 1 < r.size(); ++i) if (r[i].key == r[i + 1].key && r[i].tag > r[i + 1].tag) return false;
        return true;
    };
    cout << "| selection sort | " << show(sel) << "| " << (sameOrder(sel) ? "yes" : "no") << " |\n";
    vector<Row> st = v;
    stable_sort(st.begin(), st.end(), [](const Row& a, const Row& b) { return a.key < b.key; });
    cout << "| stable_sort | " << show(st) << "| " << (sameOrder(st) ? "yes" : "no") << " |\n";
}

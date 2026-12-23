#include <bits/stdc++.h>
using namespace std;
// A doubly linked list in arrays with a sentinel at place 0. Print the three arrays after each operation.
struct L {
    vector<int> value{0}, next{0}, prev{0};
    int insertAfter(int p, int x) { int id = (int)value.size(); value.push_back(x); next.push_back(next[p]); prev.push_back(p); prev[next[p]] = id; next[p] = id; return id; }
    void erase(int p) { next[prev[p]] = next[p]; prev[next[p]] = prev[p]; }
};
string arr(const vector<int>& v) { string s; for (int x : v) s += to_string(x) + " "; return s; }
string walk(const L& l) { string s; for (int p = l.next[0]; p != 0; p = l.next[p]) s += to_string(l.value[p]) + " "; return s; }
int main() {
    L l;
    cout << "| operation | next | prev | reading the list from the sentinel |\n|---|---|---|---|\n";
    auto row = [&](const string& op) { cout << "| " << op << " | " << arr(l.next) << "| " << arr(l.prev) << "| " << walk(l) << "|\n"; };
    row("start: only the sentinel");
    int a = l.insertAfter(0, 10);
    row("insert 10 after the sentinel (place 1)");
    int b = l.insertAfter(a, 30);
    row("insert 30 after place 1 (place 2)");
    l.insertAfter(a, 20);
    row("insert 20 after place 1 (place 3)");
    l.erase(b);
    row("erase place 2 (the value 30)");
    l.erase(a);
    row("erase place 1 (the value 10)");
}

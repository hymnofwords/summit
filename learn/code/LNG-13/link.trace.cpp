#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    vector<int> value, nxt;
    int head = -1;
    cout << "| push | position | value[] | next[] | head |\n|---:|---:|---|---|---:|\n";
    auto show = [](const vector<int>& v) {
        string s;
        for (int x : v) s += (s.empty() ? "" : ", ") + to_string(x);
        return s;
    };
    for (int v : {30, 10, 20}) {
        value.push_back(v);
        nxt.push_back(head);
        head = (int)value.size() - 1;
        cout << "| " << v << " | " << head << " | " << show(value) << " | " << show(nxt) << " | " << head << " |\n";
    }
}

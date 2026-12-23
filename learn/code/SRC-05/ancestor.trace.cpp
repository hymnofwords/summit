#include <bits/stdc++.h>
using namespace std;
// The path from the root to a vertex has weights 3, 5, 7, 9, 12 (increasing). The first weight at least P, by lower_bound.
int main() {
    vector<int> path = {3, 5, 7, 9, 12};
    cout << "| P asked | index from lower_bound | weight found | meaning |\n|---:|---:|---:|---|\n";
    for (int P : {1, 4, 7, 10, 13}) {
        int at = (int)(lower_bound(path.begin(), path.end(), P) - path.begin());
        cout << "| " << P << " | " << at << " | " << (at < (int)path.size() ? to_string(path[at]) : string("none")) << " | "
             << (at == (int)path.size() ? "every vertex on the path is lighter than P" : "the vertex closest to the root with weight at least P") << " |\n";
    }
}

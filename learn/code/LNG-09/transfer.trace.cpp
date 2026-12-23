#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<long long> bal = {100, 40, 10};
    struct Q { int u, v; long long amt; };
    vector<Q> qs = {{0, 1, 30}, {1, 2, 80}, {2, 0, 10}};
    cout << "| Step | Query | Allowed? | bal[0] | bal[1] | bal[2] |\n|---:|---|---|---:|---:|---:|\n";
    cout << "| start | — | — | " << bal[0] << " | " << bal[1] << " | " << bal[2] << " |\n";
    int step = 0;
    for (auto q : qs) {
        bool ok = (q.amt >= 0 && q.amt <= bal[q.u]);
        if (ok) { bal[q.u] -= q.amt; bal[q.v] += q.amt; }
        cout << "| " << ++step << " | " << q.u << "->" << q.v << " (" << q.amt << ") | " << (ok ? "yes" : "no")
             << " | " << bal[0] << " | " << bal[1] << " | " << bal[2] << " |\n";
    }
}

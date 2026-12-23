#include <bits/stdc++.h>
using namespace std;
// Parent links on the elevator: floors 1..15, start on 2, goal 14, up 5, down 3 (down is tried first).
int main() {
    int L = 15, a = 2, b = 14, u = 5, d = 3;
    vector<int> parent(L + 1, 0), q = {a}; parent[a] = a;
    printf("floors 1..%d, start %d, goal %d, up %d, down %d (the down button is tried first)\n\n| take from queue | found now (floor: found from) |\n|:---:|:---|\n", L, a, b, u, d);
    for (size_t head = 0; head < q.size() && !parent[b]; ++head) {
        int x = q[head]; string found;
        for (int y : {x - d, x + u}) if (y >= 1 && y <= L && !parent[y]) { parent[y] = x; q.push_back(y); found += (found.empty() ? "" : ", ") + to_string(y) + ": " + to_string(x); }
        printf("| %d | %s |\n", x, found.empty() ? "nothing new" : found.c_str());
    }
    printf("\nGoal %d has a parent, so the search stops. Walk back from the goal:\n\n", b);
    vector<int> route; string back;
    for (int x = b; x != a; x = parent[x]) { route.push_back(x); back += to_string(x) + " <- "; }
    route.push_back(a); back += to_string(a);
    printf("    %s\n\n", back.c_str());
    reverse(route.begin(), route.end()); string fwd;
    for (size_t i = 0; i < route.size(); ++i) fwd += (i ? " > " : "") + to_string(route[i]);
    printf("Reversed, the route is %s: %d presses.\n", fwd.c_str(), (int)route.size() - 1);
}

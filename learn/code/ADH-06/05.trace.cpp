#define NO_MAIN
#include "05.teach.cpp"
int main() {
    vector<int> want{1, 3, 1, 4, 1, 2, 1, 1};
    vector<Edge> roads;
    build(want, roads);
    cout << "Wanted roads for towns 1..8: 1 3 1 4 1 2 1 1. Sum 14 = 2 x (8 - 1).\n\n";
    cout << "| Road | Joins | Roads now at towns 1..8 |\n|---|---|---|\n";
    vector<int> have(8);
    int i = 0;
    for (auto [u, v] : roads) {
        ++have[u], ++have[v];
        cout << "| " << ++i << " | " << u + 1 << " - " << v + 1 << " | ";
        for (int x : have) cout << x << ' ';
        cout << "|\n";
    }
}

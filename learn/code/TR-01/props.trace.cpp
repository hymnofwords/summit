#include <bits/stdc++.h>
using namespace std;
// Adding the roads of a village of 7 hamlets one at a time and counting the separate groups.
int main() {
    int n = 7;
    vector<pair<int, int>> roads = {{1, 2}, {2, 3}, {4, 5}, {3, 1}, {5, 6}, {2, 4}, {6, 7}, {7, 1}};
    vector<int> label(n + 1);
    iota(label.begin(), label.end(), 0);
    int groups = n;
    printf("7 hamlets, no roads: %d separate groups.\n\n| road added | hamlets already joined? | groups after | what it means |\n|:---|:---|---:|:---|\n", groups);
    int built = 0;
    for (auto [a, b] : roads) {
        bool joined = label[a] == label[b];
        string meaning;
        if (joined) meaning = "closes a cycle: a wasted road";
        else {
            int from = label[b], to = label[a];
            for (int v = 1; v <= n; ++v) if (label[v] == from) label[v] = to;
            --groups;
            ++built;
            meaning = "joins two groups: a needed road";
        }
        printf("| %d-%d | %s | %d | %s |\n", a, b, joined ? "yes" : "no", groups, meaning.c_str());
    }
    printf("\nNeeded roads: %d. A group count that falls from %d to 1 needs exactly %d joining roads, which is n - 1.\n", built, n, n - 1);
}

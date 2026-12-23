#include <bits/stdc++.h>
using namespace std;
// First cut, run backwards. Roads: 1:(1,2) 2:(2,5) 3:(1,3) 4:(3,4) 5:(4,5). Closing order: 3 1 5 2 4.
int p[6];
int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
int main() {
    vector<pair<int, int>> road = {{0, 0}, {1, 2}, {2, 5}, {1, 3}, {3, 4}, {4, 5}};
    vector<int> order = {3, 1, 5, 2, 4};
    printf("Five towns and five roads: road 1 joins 1-2, road 2 joins 2-5, road 3 joins 1-3, road 4 joins 3-4, road 5 joins 4-5. Roads close in the order 3, 1, 5, 2, 4. When are towns 1 and 5 first cut apart?\n\n");
    printf("Run the film backwards: start with no roads and open them in the order 4, 2, 5, 1, 3.\n\n");
    printf("| step | road opened | joins | towns 1 and 5 connected? |\n|:---:|:---:|:---:|:---:|\n");
    for (int i = 1; i <= 5; ++i) p[i] = i;
    int step = 0, answer = 0;
    for (int j = 5; j >= 1; --j) {
        auto [u, v] = road[order[j - 1]];
        p[find(u)] = find(v);
        bool c = find(1) == find(5);
        printf("| %d | %d (closed at position %d) | %d-%d | %s |\n", ++step, order[j - 1], j, u, v, c ? "yes" : "no");
        if (c && !answer) answer = j;
    }
    printf("\nTowns 1 and 5 become connected when the road at closing position %d is opened, so the roads at positions %d to 5 join them and the roads at positions %d to 5 do not. In forward time, the first cut happens when road %d closes: after closing %d road(s) the towns are apart.\n", answer, answer, answer + 1, order[answer - 1], answer);
}

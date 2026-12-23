#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Friendships 1-2, 1-3, 2-3, 3-4, 4-5. The complement lists the pairs who are not friends.\n\n| set | all pairs friends? | no two enemies in complement? |\n|:---:|:---:|:---:|\n");
    bool adj[6][6] = {};
    for (auto [a, b] : vector<pair<int,int>>{{1,2},{1,3},{2,3},{3,4},{4,5}}) adj[a][b] = adj[b][a] = true;
    for (auto s : vector<vector<int>>{{1,2}, {1,2,3}, {3,4,5}, {1,2,3,4}}) {
        bool ok = true;
        for (size_t i = 0; i < s.size(); ++i) for (size_t j = i + 1; j < s.size(); ++j) if (!adj[s[i]][s[j]]) ok = false;
        printf("| {");
        for (size_t i = 0; i < s.size(); ++i) printf("%s%d", i ? "," : "", s[i]);
        printf("} | %s | %s |\n", ok ? "yes" : "no", ok ? "yes" : "no");
    }
}

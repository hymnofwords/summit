#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// number of different colours in every subtree: merge the smaller set into the larger
vector<int> distinctInSubtree(const vector<int>& parent, const vector<int>& colour) {
    int n = parent.size();
    vector<set<int>> bag(n);
    vector<int> answer(n);
    for (int v = n - 1; v >= 0; --v) {                           // parents have smaller numbers than children
        bag[v].insert(colour[v]);
        answer[v] = bag[v].size();
        if (v > 0) {
            int p = parent[v];
            if (bag[p].size() < bag[v].size()) swap(bag[p], bag[v]);
            bag[p].insert(bag[v].begin(), bag[v].end());
            bag[v].clear();
        }
    }
    return answer;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<int> parent(n, 0), colour(n);
    for (int v = 1; v < n; ++v) cin >> parent[v], --parent[v];
    for (int& c : colour) cin >> c;
    for (int a : distinctInSubtree(parent, colour)) cout << a << " ";
    cout << "\n";
}

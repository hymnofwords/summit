#include <bits/stdc++.h>
using namespace std;
// Eight events. The greedy choice (earliest end) against two other compatible lists: the k-th finishing time of greedy is never later.
int main() {
    vector<pair<int, int>> greedy = {{1, 4}, {5, 7}, {8, 11}};
    vector<pair<int, int>> a = {{3, 5}, {5, 7}, {8, 11}};
    vector<pair<int, int>> b = {{0, 6}, {6, 10}};
    cout << "Greedy takes (1,4) (5,7) (8,11). List A is (3,5) (5,7) (8,11). List B is (0,6) (6,10).\n\n";
    cout << "| k | greedy k-th finish | list A k-th finish | list B k-th finish | greedy ahead of A? | greedy ahead of B? |\n|---:|---:|---:|---:|---|---|\n";
    for (size_t k = 0; k < greedy.size(); ++k) {
        cout << "| " << k + 1 << " | " << greedy[k].second << " | " << a[k].second << " | ";
        if (k < b.size()) cout << b[k].second; else cout << "-";
        cout << " | " << (greedy[k].second <= a[k].second ? "yes" : "NO") << " | ";
        if (k < b.size()) cout << (greedy[k].second <= b[k].second ? "yes" : "NO"); else cout << "-";
        cout << " |\n";
    }
}

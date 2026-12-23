#include <bits/stdc++.h>
using namespace std;
// Permutation 3 1 2. Each neighbour swap changes the number of out-of-order pairs by exactly 1.
int pairs(const vector<int>& p) { int c = 0; for (size_t i = 0; i < p.size(); ++i) for (size_t j = i + 1; j < p.size(); ++j) c += p[i] > p[j]; return c; }
int main() {
    vector<int> p = {3, 1, 2};
    printf("start 3 1 2: out-of-order pairs = %d\n\nExactly 4 moves: 2 to sort it, then swap a neighbouring pair and swap it back.\n\n| move | swap positions | numbers after | out-of-order pairs | parity |\n|---:|---|---|---:|---|\n", pairs(p));
    int moves[][2] = {{0, 1}, {1, 2}, {0, 1}, {0, 1}};
    int step = 0;
    for (auto& m : moves) {
        swap(p[m[0]], p[m[1]]);
        printf("| %d | %d and %d | %d %d %d | %d | %s |\n", ++step, m[0] + 1, m[1] + 1, p[0], p[1], p[2], pairs(p), pairs(p) % 2 ? "odd" : "even");
    }
    printf("\nThe pair count went 2, 1, 0, 1, 0: odd and even take turns, so after k moves its parity is the parity of k plus the start.\n");
}

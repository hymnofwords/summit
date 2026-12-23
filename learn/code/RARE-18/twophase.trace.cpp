#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("Minimise 2x + 3y with x + y at least 4, x at most 3, y at most 3.\n");
    puts("| x | y | x + y at least 4 | cost |\n|:---:|:---:|:---:|:---:|");
    int pts[5][2] = {{0, 0}, {3, 0}, {3, 1}, {1, 3}, {3, 3}};
    for (auto& p : pts)
        printf("| %d | %d | %s | %d |\n", p[0], p[1], p[0] + p[1] >= 4 ? "holds" : "broken", 2 * p[0] + 3 * p[1]);
}

#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("x leaves 2 on division by 3, 3 by 5, and 2 by 7.\n\n| condition used | candidates tried | x so far | modulus |\n|:---|:---|:---:|:---:|\n| none | - | 0 | 1 |\n");
    int x = 0, m = 1;
    for (auto [r, n] : vector<pair<int, int>>{{2, 3}, {3, 5}, {2, 7}}) {
        string tried;
        int y = x;
        while (true) { tried += to_string(y) + " "; if (y % n == r) break; y += m; }
        x = y; m *= n;
        printf("| %d mod %d | %s| %d | %d |\n", r, n, tried.c_str(), x, m);
    }
    printf("\nSmallest answer %d, repeating every %d.\n", x, m);
}

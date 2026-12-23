#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("The turn from (0,0) to (4,1), then on to a third point.\n\n| third point | cross product | value | turn |\n|:---:|:---|:---:|:---:|\n");
    for (auto [x, y] : vector<pair<int, int>>{{3, 3}, {6, 0}, {8, 2}}) {
        int v = 4 * y - 1 * x;
        printf("| (%d,%d) | 4 x %d - 1 x %d | %d | %s |\n", x, y, y, x, v, v > 0 ? "left" : v < 0 ? "right" : "straight");
    }
}

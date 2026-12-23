#include <bits/stdc++.h>
using namespace std;
int main() {
    auto ways = [](int a, int b) { double r = 1; for (int i = 1; i <= b; ++i) r = r * (a + i) / i; return (int)llround(r); };
    printf("A 4 by 4 grid with blocked cells (2,2) and (3,3); the goal (4,4) is listed last.\n\n| cell | all paths from start | subtract | first-hit count |\n|:---:|:---:|:---|:---:|\n");
    int a = ways(1, 1), b = ways(2, 2) - a * ways(1, 1), g = ways(3, 3) - a * ways(2, 2) - b * ways(1, 1);
    printf("| (2,2) | %d | nothing before it | %d |\n| (3,3) | %d | %d x %d | %d |\n| (4,4) | %d | %d x %d and %d x %d | %d |\n", ways(1, 1), a, ways(2, 2), a, ways(1, 1), b, ways(3, 3), a, ways(2, 2), b, ways(1, 1), g);
    printf("\n%d paths avoid both blocked cells.\n", g);
}

#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000049 + 68);
    int span = 8 + rng() % 40, n = 1 + rng() % 8;
    set<int> days;
    while ((int)days.size() < n) days.insert(1 + (int)(rng() % span));
    int c1 = 1 + rng() % 10, c7 = 1 + rng() % 30, c30 = 1 + rng() % 60;
    printf("%d\n", (int)days.size());
    bool first = true;
    for (int d : days) { printf(first ? "%d" : " %d", d); first = false; }
    printf("\n%d %d %d\n", c1, c7, c30);
}

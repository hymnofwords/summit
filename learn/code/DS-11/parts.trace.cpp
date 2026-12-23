#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Parts: five of size 5 and two of size 1. The five 5s become bundles of 1, 2 and 2.\n\n| bundle added | totals reachable |\n|:---:|:---|\n| none | 0 |\n");
    set<int> can = {0};
    for (int w : {1, 1, 5, 10, 10}) { vector<int> more; for (int s : can) more.push_back(s + w); can.insert(more.begin(), more.end()); printf("| %d | ", w); for (int s : can) printf("%d ", s); printf("|\n"); }
}

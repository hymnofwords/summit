#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("A path of four vertices 1-2-3-4 with weights 5, 1, 1, 5, rooted at 1, processed from the far end.\n\n| vertex | taken | left out |\n|:---:|:---:|:---:|\n");
    int w[4] = {5, 1, 1, 5}, take = 0, skip = 0;
    for (int v = 3; v >= 0; --v) {
        int t = w[v] + skip, s = max(take, skip);
        take = t, skip = s;
        printf("| %d | %d | %d |\n", v + 1, take, skip);
    }
}

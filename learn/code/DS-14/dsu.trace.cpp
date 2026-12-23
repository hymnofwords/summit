#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("Edges 1-2, 3-4, 2-3. One structure answers a query and is rolled back.\n\n| step | log length | groups |\n|:---|:---:|:---:|\n");
    printf("| start | 0 | 4 |\n| add 1-2 | 1 | 3 |\n| add 3-4 | 2 | 2 |\n| roll back | 0 | 4 |\n| add 2-3 | 1 | 3 |\n");
}

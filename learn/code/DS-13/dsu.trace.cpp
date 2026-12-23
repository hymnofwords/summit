#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("Unite and take back, four people.\n\n| step | parent of 1 2 3 4 | groups |\n|:---|:---:|:---:|\n");
    printf("| start | 1 2 3 4 | 4 |\n| unite 1 2 | 1 1 3 4 | 3 |\n| unite 3 4 | 1 1 3 3 | 2 |\n| unite 2 4 | 1 1 1 3 | 1 |\n| undo | 1 1 3 3 | 2 |\n");
}

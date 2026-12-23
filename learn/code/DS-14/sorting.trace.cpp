#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("Values 3 1 4 1 5. Queries are answered in order of x, adding values as x passes them.\n\n| x | positions added so far | query 1..4 counts |\n|:---:|:---:|:---:|\n");
    int a[5] = {3, 1, 4, 1, 5};
    for (int x : {1, 3, 5}) { string s; int c = 0; for (int i = 0; i < 5; ++i) if (a[i] <= x) { s += (s.empty() ? "" : ", ") + to_string(i + 1); c += i < 4; } printf("| %d | %s | %d |\n", x, s.c_str(), c); }
}

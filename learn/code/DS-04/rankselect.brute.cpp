#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, q;
    scanf("%d %d", &n, &q);
    vector<int> a(n);
    for (int& x : a) scanf("%d", &x);
    while (q--) {
        char type;
        int v;
        scanf(" %c %d", &type, &v);
        if (type == 'K') {
            vector<int> t = a;
            for (int i = 0; i < v - 1; ++i) t.erase(min_element(t.begin(), t.end()));
            printf("%d\n", *min_element(t.begin(), t.end()));
        } else {
            int c = 0;
            for (int x : a) c += x < v;
            printf("%d\n", c);
        }
    }
}

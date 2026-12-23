#include <bits/stdc++.h>
using namespace std;
int main() {
    int q;
    scanf("%d", &q);
    set<int> s;
    while (q--) {
        char op;
        int x;
        scanf(" %c %d", &op, &x);
        if (op == 'I') printf("%d\n", (int)s.insert(x).second);
        else if (op == 'D') printf("%d\n", (int)s.erase(x));
        else if (op == 'K') {
            if (x < 1 || x > (int)s.size()) puts("-1");
            else { auto it = s.begin(); advance(it, x - 1); printf("%d\n", *it); }
        } else {
            int c = 0;
            for (int v : s) if (v < x) ++c;
            printf("%d\n", c);
        }
    }
}

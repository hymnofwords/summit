#include <bits/stdc++.h>
using namespace std;
struct N { int key; N *l = nullptr, *r = nullptr; };
int main() {
    int n;
    scanf("%d", &n);
    N* root = nullptr;
    vector<N*> all;
    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        N* z = new N{x};
        all.push_back(z);
        if (!root) { root = z; continue; }
        N* c = root;
        for (;;) {
            N*& nx = x < c->key ? c->l : c->r;
            if (!nx) { nx = z; break; }
            c = nx;
        }
    }
    function<void(N*, int, int&, long long&)> walk = [&](N* v, int d, int& h, long long& s) {
        if (!v) return;
        h = max(h, d + 1);
        s += d;
        walk(v->l, d + 1, h, s);
        walk(v->r, d + 1, h, s);
    };
    int h = 0;
    long long s = 0;
    walk(root, 0, h, s);
    printf("%d %lld\n", h, s);
    for (N* p : all) delete p;
}

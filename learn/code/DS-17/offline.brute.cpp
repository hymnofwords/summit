#include <iostream>
#include <vector>
int main() {
    int q;
    std::cin >> q;
    struct P { long long x, y, v; };
    std::vector<P> ps;
    while (q--) {
        int op;
        long long a, b, c, d = 0;
        std::cin >> op >> a >> b >> c;
        if (op == 1) ps.push_back({a, b, c});
        else {
            std::cin >> d;
            long long s = 0;
            for (auto p : ps)
                if (a <= p.x && p.x <= c && b <= p.y && p.y <= d) s += p.v;
            std::cout << s << '\n';
        }
    }
}

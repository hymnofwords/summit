#include <iostream>
#include <map>
int main() {
    int q;
    std::cin >> q;
    std::map<long long, long long> at;
    while (q--) {
        int op;
        long long a, b = 0;
        std::cin >> op >> a;
        if (op != 3) std::cin >> b;
        if (op == 1) at[a] += b;
        else if (op == 2) {
            long long s = 0;
            for (auto [p, v] : at)
                if (a <= p && p <= b) s += v;
            std::cout << s << '\n';
        } else {
            long long s = 0, found = -1;
            for (auto [p, v] : at) {
                s += v;
                if (s >= a) { found = p; break; }
            }
            std::cout << found << '\n';
        }
    }
}

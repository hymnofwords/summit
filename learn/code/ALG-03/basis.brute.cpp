#include <iostream>
#include <set>
int main() {
    int n, q;
    std::cin >> n >> q;
    std::set<unsigned long long> made{0};
    int rank = 0;
    for (int i = 0; i < n; ++i) {
        unsigned long long x;
        std::cin >> x;
        if (made.count(x)) continue;
        ++rank;
        std::set<unsigned long long> next = made;
        for (auto v : made) next.insert(v ^ x);
        made = next;
    }
    std::cout << rank << '\n';
    while (q--) {
        unsigned long long t;
        std::cin >> t;
        std::cout << (made.count(t) ? "YES\n" : "NO\n");
    }
}

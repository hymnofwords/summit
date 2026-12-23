#include "interp.hpp"
#include "io.hpp"
// Smallest d whose interpolation through the first d+1 values matches every other value,
// with at least two values left over to check.
int main() {
    int n;
    unsigned long long N;
    std::cin >> n >> N;
    Poly v = read_poly(n);
    bool zero = true;
    for (int x : v) zero = zero && x == 0;
    if (zero && n >= 2) {
        std::cout << "-1 0\n";
        return 0;
    }
    for (int d = 0; d + 3 <= n; ++d) {
        Poly head = cut(v, d + 1);
        bool ok = true;
        for (int i = d + 1; i < n; ++i) ok = ok && lagrange_consecutive(head, i) == v[i];
        if (ok) {
            std::cout << d << ' ' << lagrange_consecutive(head, static_cast<long long>(N)) << '\n';
            return 0;
        }
    }
    std::cout << "unsure\n";
}

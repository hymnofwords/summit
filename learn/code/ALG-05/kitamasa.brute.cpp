#include <vector>
#include "io.hpp"
// Companion-matrix power, O(k^3 log n).
using Mat = std::vector<Poly>;
static Mat times(const Mat& a, const Mat& b) {
    int k = static_cast<int>(a.size());
    Mat c(k, Poly(k, 0));
    for (int i = 0; i < k; ++i)
        for (int j = 0; j < k; ++j)
            for (int l = 0; l < k; ++l) c[i][j] = add(c[i][j], mul(a[i][l], b[l][j]));
    return c;
}
int main() {
    int k;
    unsigned long long n;
    std::cin >> k >> n;
    Poly c = read_poly(k), first = read_poly(k);
    Mat step(k, Poly(k, 0)), result(k, Poly(k, 0));
    for (int i = 0; i + 1 < k; ++i) step[i][i + 1] = 1;
    for (int i = 0; i < k; ++i) step[k - 1][i] = c[k - 1 - i], result[i][i] = 1;
    for (; n; n >>= 1, step = times(step, step))
        if (n & 1) result = times(result, step);
    int answer = 0;
    for (int i = 0; i < k; ++i) answer = add(answer, mul(result[0][i], first[i]));
    std::cout << answer << ' ' << answer << '\n';
}

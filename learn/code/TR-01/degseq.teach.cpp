// Degrees of a tree, teaching version.
// Input: n, then d_1 .. d_n. Output: NO if no tree on nodes 1..n has these degrees; otherwise YES and the number of leaves (degree 1).
#include <iostream>
#include <vector>
// [region solve]
bool treeWithDegrees(const std::vector<long long>& degree) {
    long long n = (long long)degree.size();
    if (n == 1) return degree[0] == 0;                      // a single node has no edge
    long long sum = 0;
    for (long long d : degree) {
        if (d < 1) return false;                            // in a tree on 2 or more nodes nobody is left alone
        sum += d;
    }
    return sum == 2 * (n - 1);                              // the handshake rule for exactly n - 1 edges
}
// [endregion]

int main() {
    int n;
    std::cin >> n;
    std::vector<long long> degree(n);
    for (auto& d : degree) std::cin >> d;
    if (!treeWithDegrees(degree)) { std::cout << "NO\n"; return 0; }
    int leaves = 0;
    for (long long d : degree) leaves += d == 1;
    std::cout << "YES " << leaves << "\n";
}

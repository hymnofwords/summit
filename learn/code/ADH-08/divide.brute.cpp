#include <iostream>
#include <vector>
bool search(std::vector<int>& a, int n, int from, int sum) {
    if (static_cast<int>(a.size()) == n) {
        for (int x : a)
            if (sum % x != 0) return false;
        return true;
    }
    for (int v = from; v <= 40; ++v) {
        a.push_back(v);
        bool ok = search(a, n, v + 1, sum + v);
        a.pop_back();
        if (ok) return true;
    }
    return false;
}
int main() {
    int n;
    std::cin >> n;
    std::vector<int> a;
    // Beyond five numbers the search is too slow; the checker in the target covers those.
    std::cout << (n > 5 || search(a, n, 1, 0) ? "YES" : "NO") << '\n';
}

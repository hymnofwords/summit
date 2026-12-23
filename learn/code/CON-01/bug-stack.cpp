// CON-01.05 Stack overflow: adding the fees with recursion, one call per book.
// Each call first handles the rest of the list, then adds its own book, so every call waits on the stack.
#include <iostream>
#include <vector>
std::vector<long long> fee;
long long total = 0;
void addFrom(int i) {
    if (i == (int)fee.size()) return;
    addFrom(i + 1);                               // 200000 books = 200000 calls waiting at once
    total += fee[i];
}
int main() {
    int n;
    std::cin >> n;
    fee.resize(n);
    for (int i = 0; i < n; i++) {
        long long due, returned;
        std::cin >> due >> returned;
        long long f = returned > due ? 3 * (returned - due) : 0;
        fee[i] = f > 40 ? 40 : f;
    }
    addFrom(0);
    std::cout << total << "\n";
    return 0;
}

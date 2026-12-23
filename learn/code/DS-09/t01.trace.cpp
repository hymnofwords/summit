#include "trace.hpp"
#include "lazy_point.hpp"
int main() {
    RangeAddPoint t(office);
    t.add(2, 6, 5);
    std::cout << "| Node | Covers | Note left behind |\n|---|---|---|\n";
    level_order(8, [&](int k, int lo, int hi) {
        if (t.note[k] != 0) std::cout << "| " << k << " | " << range(lo, hi) << " | +" << t.note[k] << " |\n";
    });
    std::cout << "\n| Element | Start | Notes on its path | Current value |\n|---|---|---|---|\n";
    for (int i : {0, 2, 3, 5, 6, 7}) {
        long long now = t.get(i);
        std::cout << "| " << i << " | " << office[i] << " | " << now - office[i] << " | " << now << " |\n";
    }
}

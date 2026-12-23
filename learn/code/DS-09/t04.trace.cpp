#include "trace.hpp"
#include "min_count.hpp"
int main() {
    std::vector<long long> zero(12, 0);
    MinCountTree t(zero);
    std::cout << "| Event | Guards per metre, positions 0 to 11 | Minimum | Count | Unwatched metres |\n|---|---|---|---|---|\n";
    auto row = [&](const std::string& what) {
        MinCountTree copy = t;
        std::cout << "| " << what << " | ";
        for (int i = 0; i < 12; ++i) std::cout << copy.query(i, i).low << (i < 11 ? " " : "");
        Best b = copy.query(0, 11);
        std::cout << " | " << b.low << " | " << b.count << " | " << (b.low == 0 ? b.count : 0) << " |\n";
    };
    row("start");
    t.add(1, 4, 1); row("guard A takes [1, 4]");
    t.add(3, 8, 1); row("guard B takes [3, 8]");
    t.add(10, 11, 1); row("guard C takes [10, 11]");
    t.add(1, 4, -1); row("guard A leaves");
    t.add(0, 2, 1); row("guard D takes [0, 2]");
    t.add(9, 9, 1); row("guard E takes [9, 9]");
}

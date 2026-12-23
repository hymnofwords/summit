#include "trace.hpp"
#include "assign_add.hpp"
static std::string say(const Note& n) {
    if (n.sets) return "set " + std::to_string(n.value) + (n.add ? ", then add " + std::to_string(n.add) : "");
    if (n.add) return "add " + std::to_string(n.add);
    return "nothing";
}
int main() {
    std::cout << "| Already waiting | New note | One note that does both |\n|---|---|---|\n";
    Note add3{false, 0, 3}, add2{false, 0, 2}, set10{true, 10, 0}, set4{true, 4, 0};
    for (auto [older, newer] : {std::pair{add3, add2}, std::pair{add3, set10}, std::pair{set10, add2}, std::pair{set10, set4}})
        std::cout << "| " << say(older) << " | " << say(newer) << " | " << say(compose(newer, older)) << " |\n";
    AssignAddTree t(office);
    std::vector<long long> a = office;
    std::cout << "\n| Operation | Array afterwards | Sum of [0, 7] | Note on node 3 ([4, 7]) |\n|---|---|---|---|\n";
    auto row = [&](const std::string& what) {
        AssignAddTree copy = t;  // reading must not disturb the notes we show
        std::cout << "| " << what << " | ";
        for (int i = 0; i < 8; ++i) std::cout << copy.sum(i, i) << (i < 7 ? " " : "");
        std::cout << " | " << t.t[1].sum << " | " << say(t.t[3].pend) << " |\n";
    };
    row("start");
    t.add(4, 7, 3); row("add 3 to [4, 7]");
    t.assign(2, 7, 10); row("set [2, 7] to 10");
    t.add(4, 7, 2); row("add 2 to [4, 7]");
    t.assign(5, 5, 0); row("set [5, 5] to 0");
}

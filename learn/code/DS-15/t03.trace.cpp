#include <cstdio>
#include "pbds.hpp"
int main() {
    RankedBag bag;
    auto list = [&] {
        for (auto& [v, id] : bag.items) std::printf("%lld#%d ", v, id);
    };
    std::printf("| Call | Stored pairs afterwards (value#id) | Answer |\n|---|---|---|\n");
    for (long long x : {70, 40, 90, 40, 55}) {
        bag.insert(x);
        std::printf("| insert(%lld) | ", x);
        list();
        std::printf("| |\n");
    }
    auto row = [&](const char* call, long long answer) {
        std::printf("| %s | ", call);
        list();
        std::printf("| %lld |\n", answer);
    };
    row("count_less(55)", bag.count_less(55));
    row("count(40)", bag.count(40));
    row("kth(0)", bag.kth(0));
    row("kth(2)", bag.kth(2));
    row("erase_one(40)", bag.erase_one(40));
    row("count(40)", bag.count(40));
    row("count_less(100)", bag.count_less(100));
}

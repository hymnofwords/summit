#include <bit>
#include "gauss.hpp"
#include "trace.hpp"
int main() {
    // unknowns x0 x1 x2; bit 3 is the right side
    std::vector<std::uint64_t> rows{0b1011, 0b0110, 0b1101};
    auto show = [&](const char* when) {
        std::printf("| %s |", when);
        for (auto r : rows)
            std::printf(" x0=%d x1=%d x2=%d : %d |", int(r & 1), int((r >> 1) & 1), int((r >> 2) & 1), int((r >> 3) & 1));
        std::printf("\n");
    };
    std::printf("| Step | Row A | Row B | Row C |\n|---|---|---|---|\n");
    show("Start");
    std::size_t done = 0;
    for (int col = 0; col < 3 && done < rows.size(); ++col) {
        std::size_t r = done;
        while (r < rows.size() && !((rows[r] >> col) & 1)) ++r;
        if (r == rows.size()) continue;
        std::swap(rows[done], rows[r]);
        for (std::size_t i = 0; i < rows.size(); ++i)
            if (i != done && ((rows[i] >> col) & 1)) rows[i] ^= rows[done];
        ++done;
        show(("After column x" + std::to_string(col)).c_str());
    }
    Solution s = solve_gf2({0b1011, 0b0110, 0b1101}, 3);
    std::printf("\npossible=%d, free variables=%d, one solution x0=%d x1=%d x2=%d\n", int(s.possible), s.free_variables,
                int(s.one & 1), int((s.one >> 1) & 1), int((s.one >> 2) & 1));
}

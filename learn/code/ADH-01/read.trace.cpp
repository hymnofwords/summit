// Prints the traces for ADH-01.02. The input names the part:
//   bus      the sample of "Bus over capacity" worked by hand, under both readings of the order of events
//   heights  the sample of "Height changes" under both readings of "how many times the height changes"
#include <cstdio>
#include <iostream>
#include <set>
#include <string>
#include <vector>

int main() {
    std::string part;
    std::cin >> part;
    if (part == "bus") {
        int c = 10;
        std::vector<int> off = {0, 2, 4, 0, 8}, on = {6, 5, 3, 6, 2};
        int n = (int)off.size();
        long long load = 0;
        int firstA = -1, firstB = -1;
        std::printf("Capacity %d.\n\n| Stop | Get off | Get on | Reading A: off first, load after the stop | Reading B: on first, highest load during the stop |\n|---:|---:|---:|---:|---:|\n", c);
        for (int i = 0; i < n; i++) {
            long long peakB = load + on[i];          // reading B: everyone boards before anyone leaves
            load = load - off[i] + on[i];            // reading A: people leave, then board
            if (load > c && firstA < 0) firstA = i + 1;
            if (peakB > c && firstB < 0) firstB = i + 1;
            std::printf("| %d | %d | %d | %lld%s | %lld%s |\n", i + 1, off[i], on[i], load, load > c ? " (over)" : "", peakB, peakB > c ? " (over)" : "");
        }
        std::printf("\nReading A answers %d. Reading B answers %d.\n", firstA, firstB);
    } else if (part == "heights") {
        std::vector<int> h = {4, 4, 7, 4, 9};
        int changes = 0;
        for (size_t i = 1; i < h.size(); i++) if (h[i] != h[i - 1]) changes++;
        std::set<int> distinct(h.begin(), h.end());
        std::printf("Heights:");
        for (int x : h) std::printf(" %d", x);
        std::printf("\n\nReading A (neighbours that differ): %d.\nReading B (different heights, minus one): %d - 1 = %d.\n",
                    changes, (int)distinct.size(), (int)distinct.size() - 1);
    }
    return 0;
}

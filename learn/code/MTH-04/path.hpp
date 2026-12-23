#pragma once
#include <string>
#include <vector>

// [region insert]
// Every round-robin result table has a line of players in which each beat the next one.
// Add players one at a time, each just before the first player that they beat.
inline std::vector<int> winning_line(const std::vector<std::string>& beats) {
    std::vector<int> line;
    for (int v = 0; v < static_cast<int>(beats.size()); ++v) {
        std::size_t at = 0;
        while (at < line.size() && beats[v][line[at]] != '1') ++at;
        line.insert(line.begin() + static_cast<std::ptrdiff_t>(at), v);
    }
    return line;
}
// [endregion]

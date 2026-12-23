#include <iostream>
#include <map>
#include <string>
#include <vector>
int main() {
    std::vector<int> a = {5, 2, 5, 7, 2, 5};
    std::map<int, int> last;
    std::string marks(a.size(), '.');
    std::cout << "| Read index r | Value | Marks, index 0 to 5 | Questions with this r: answer |\n|---|---|---|---|\n";
    std::vector<std::pair<int, int>> queries = {{0, 2}, {1, 3}, {0, 4}, {2, 5}, {0, 5}};
    for (int r = 0; r < static_cast<int>(a.size()); ++r) {
        if (last.count(a[r])) marks[last[a[r]]] = '0';
        marks[r] = '1';
        last[a[r]] = r;
        std::string said;
        for (auto [l, end] : queries) {
            if (end != r) continue;
            int c = 0;
            for (int i = l; i <= r; ++i) c += marks[i] == '1';
            if (!said.empty()) said += "; ";
            said += "[" + std::to_string(l) + ", " + std::to_string(end) + "]: " + std::to_string(c);
        }
        std::cout << "| " << r << " | " << a[r] << " | `" << marks << "` | " << (said.empty() ? "none" : said) << " |\n";
    }
}

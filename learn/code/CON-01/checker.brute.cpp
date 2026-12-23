// Different method: split everything into vectors first; recognise numbers with a regular expression.
#include <cmath>
#include <iostream>
#include <regex>
#include <sstream>
#include <string>
#include <vector>
int main() {
    std::string mode;
    double eps = 0;
    std::cin >> mode;
    if (mode == "float") std::cin >> eps;
    std::vector<std::string> block[2];
    for (int b = 0; b < 2; b++) {
        int c;
        std::cin >> c;
        std::string line;
        std::getline(std::cin, line);
        for (int i = 0; i < c; i++) { std::getline(std::cin, line); block[b].push_back(line); }
    }
    if (mode == "exact") {
        size_t common = std::min(block[0].size(), block[1].size());
        size_t k = 0;
        while (k < common && block[0][k] == block[1][k]) k++;
        if (k == common && block[0].size() == block[1].size()) std::cout << "OK\n";
        else std::cout << "WRONG: line " << k + 1 << " differs\n";
        return 0;
    }
    std::vector<std::string> tok[2];
    for (int b = 0; b < 2; b++)
        for (auto& line : block[b]) {
            std::istringstream in(line);
            std::string w;
            while (in >> w) tok[b].push_back(w);
        }
    static const std::regex number(R"([+-]?(\d+\.?\d*|\.\d+)([eE][+-]?\d+)?)");
    size_t n = std::max(tok[0].size(), tok[1].size());
    for (size_t k = 0; k < n; k++) {
        if (k >= tok[1].size()) { std::cout << "WRONG: output ended early at token " << k + 1 << "\n"; return 0; }
        if (k >= tok[0].size()) { std::cout << "WRONG: extra output at token " << k + 1 << "\n"; return 0; }
        const std::string &x = tok[0][k], &y = tok[1][k];
        bool same;
        if (mode == "nocase") {
            same = x.size() == y.size();
            for (size_t i = 0; same && i < x.size(); i++) same = std::tolower((unsigned char)x[i]) == std::tolower((unsigned char)y[i]);
        } else if (mode == "float" && std::regex_match(x, number) && std::regex_match(y, number)) {
            double a = std::stod(x), b = std::stod(y);
            same = std::fabs(a - b) <= eps * std::max(1.0, std::fabs(a)) + 1e-15;
        } else {
            same = x == y;
        }
        if (!same) { std::cout << "WRONG: token " << k + 1 << " expected " << x << " got " << y << "\n"; return 0; }
    }
    std::cout << "OK\n";
}

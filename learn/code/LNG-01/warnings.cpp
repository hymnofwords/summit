#include <iostream>
#include <vector>

int countAbove(const std::vector<int>& marks, int line) {
    int above = 0;
    for (int i = 0; i < marks.size(); i++)
        if (marks[i] > line) above++;
}

int sumOf(const std::vector<int>& marks) {
    int total;
    for (int x : marks) total += x;
    return total;
}

int main() {
    int n;
    std::cin >> n;
    std::vector<int> marks(n);
    for (int i = 0; i < n; i++) std::cin >> marks[i];
    int best = 0;
    for (int i = 0; i < n; i++) {
        int n = marks[i];
        std::cout << n << "\n";
    }
    std::cout << countAbove(marks, 50) << " " << sumOf(marks) << "\n";
}

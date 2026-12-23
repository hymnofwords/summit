#include <iostream>
#include <vector>

int main() {
    std::vector<int> scores = {70, 85, 90};      // indexes 0, 1, 2
    int total = 0;
    for (int i = 0; i <= 3; i++)                 // bug: <= 3 also visits index 3
        total += scores[i];
    std::cout << "Total: " << total << "\n";
}

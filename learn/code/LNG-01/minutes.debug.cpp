// "Practice log" with a debug line on the error channel (std::cerr). The judge reads only std::cout.
#include <iostream>

int main() {
    int n;
    std::cin >> n;
    long long total = 0;
    int longest = 0;
    for (int i = 0; i < n; i++) {
        int minutes;
        std::cin >> minutes;
        total += minutes;
        if (minutes > longest) longest = minutes;
        std::cerr << "after session " << i + 1 << ": total " << total << "\n";   // debug only
    }
    std::cout << total << " " << longest << "\n";
}

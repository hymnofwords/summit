// CON-01.05 Runtime error with a correct answer: main ends with "return 1", which means "I failed".
#include <iostream>
int main() {
    int n;
    std::cin >> n;
    int total = 0;
    for (int i = 0; i < n; i++) {
        int age;
        std::cin >> age;
        total += age < 12 ? 5 : (age < 65 ? 9 : 6);
    }
    std::cout << total << "\n";
    return 1;                                     // should be 0
}

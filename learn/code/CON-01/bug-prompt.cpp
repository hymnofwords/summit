// CON-01.05 Wrong answer: the program talks to a person, but the judge is not a person.
#include <iostream>
int main() {
    int n;
    std::cout << "Enter n: ";                    // the judge reads this as part of the answer
    std::cin >> n;
    int total = 0;
    for (int i = 0; i < n; i++) {
        int age;
        std::cin >> age;
        total += age < 12 ? 5 : (age < 65 ? 9 : 6);
    }
    std::cout << "Total: " << total << "\n";
    return 0;
}

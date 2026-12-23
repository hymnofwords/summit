// CON-01.05 Out of range: the loop runs one step too far (i <= n) and reads ages[n], which does not exist.
#include <iostream>
#include <vector>
int main() {
    int n;
    std::cin >> n;
    std::vector<int> ages(n);
    for (int i = 0; i < n; i++) std::cin >> ages[i];
    int total = 0;
    for (int i = 0; i <= n; i++) total += ages[i] < 12 ? 5 : (ages[i] < 65 ? 9 : 6);   // bug: i <= n
    std::cout << total << "\n";
    return 0;
}

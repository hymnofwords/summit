#include <compare>
#include <iostream>
#include <string>
using namespace std;

struct Seat {
    int row, number;
    auto operator<=>(const Seat&) const = default;
};

string word(strong_ordering c) {
    return c < 0 ? "less" : c > 0 ? "greater" : "equal";
}

int main() {
    cout << "5 <=> 7: " << word(5 <=> 7) << "\n";
    cout << "(3,9) <=> (4,1): " << word(Seat{3, 9} <=> Seat{4, 1}) << "\n";
    cout << "(3,9) <=> (3,9): " << word(Seat{3, 9} <=> Seat{3, 9}) << "\n";
    cout << "(3,9) <=> (3,2): " << word(Seat{3, 9} <=> Seat{3, 2}) << "\n";
    cout << "(3,9) >= (3,2): " << (Seat{3, 9} >= Seat{3, 2}) << "\n";
}

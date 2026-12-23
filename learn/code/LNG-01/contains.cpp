#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<std::string, int> age = {{"Ana", 31}, {"Ben", 27}};
    if (age.contains("Ana")) std::cout << age["Ana"] << "\n";   // contains() is new in C++20
}

#include "puzzles.hpp"
#include <iostream>
int main(){int n;std::cin>>n;std::vector<int>a(n);for(int &x:a)std::cin>>x;std::cout<<min_flips(a)<<'\n';}

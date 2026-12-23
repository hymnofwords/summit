#include "puzzles.hpp"
#include <iostream>
int main(){int n;std::cin>>n;std::vector<int>a(n);for(int &x:a)std::cin>>x;auto f=pancake_sort(a);std::cout<<f.size();for(int k:f)std::cout<<' '<<k;std::cout<<'\n';}

#include <iostream>
#include "grundy.hpp"
int main(){
    int n;std::cin>>n;std::vector<U64>a(n);for(auto&x:a)std::cin>>x;
    std::cout<<(stair_value(a)?"WIN":"LOSE")<<'\n';
}
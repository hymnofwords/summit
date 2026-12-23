#include <iostream>
#include "grundy.hpp"
int main(){
    int p;std::cin>>p;std::vector<U64>a(p);for(auto&x:a)std::cin>>x;
    std::cout<<(misere_win(a)?"WIN":"LOSE")<<'\n';
}
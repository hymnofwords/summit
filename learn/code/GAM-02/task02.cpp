#include <iostream>
#include "grundy.hpp"
int main(){
    int p;std::cin>>p;std::vector<int>a(p);for(int&x:a)std::cin>>x;
    auto g=split_grundy(*std::max_element(a.begin(),a.end()));
    int sum=0;for(int x:a)sum^=g[x];
    std::cout<<(sum?"WIN":"LOSE")<<'\n';
}
#include <iostream>
#include "grundy.hpp"
int main(){
    int n,k;std::cin>>n>>k;std::vector<int>m(k);for(int&x:m)std::cin>>x;
    std::cout<<subtraction_grundy(n,m)[n]<<'\n';
}
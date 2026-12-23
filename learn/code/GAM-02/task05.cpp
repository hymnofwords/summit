#include <iostream>
#include "grundy.hpp"
int main(){
    int p;std::cin>>p;int sum=0;
    while(p--){U64 a;std::cin>>a;sum^=half_grundy(a);}
    std::cout<<sum<<'\n';
}
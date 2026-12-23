#include <iostream>
#include "sat.hpp"
int main(){
    int n,m,k;std::cin>>n>>m>>k;std::vector<std::array<int,2>>f(m);ThreeClauses g(k);
    for(auto&cl:f)for(int&x:cl)std::cin>>x;
    for(auto&cl:g)for(int&x:cl)std::cin>>x;
    bool a=false,b=false;
    for(int bits=0;bits<(1<<n);++bits){std::vector<bool>v(n);for(int i=0;i<n;++i)v[i]=(bits>>i)&1;a|=check_formula(f,v);b|=check_formula(g,v);}
    std::cout<<a<<" 1 "<<a<<" 1 "<<b<<" 1\n";
}
#include <iostream>
#include "sat.hpp"
int main(){
    int n,m;std::cin>>n>>m;TwoSat ts(n);
    while(m--){int u,a,v,b;std::cin>>u>>a>>v>>b;ts.forbid(lit(u,a!=0),lit(v,b!=0));}
    std::cout<<(ts.solve()?"YES":"NO")<<'\n';
}
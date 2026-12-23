#include <iostream>
#include "tree.hpp"
int main(){
    int n,q; std::cin>>n>>q;
    std::vector<std::vector<int>> g(n);
    for(int v=1;v<n;++v){int p;std::cin>>p;g[p].push_back(v);g[v].push_back(p);}
    std::vector<I64>a(n);for(auto&x:a)std::cin>>x;
    Tour t(g); SubtreeSums s(t,a); PathSums p(t,a);
    auto d=distinct_colours(t,a);
    for(int u=0;u<n;++u)std::cout<<d[u]<<' ';
    std::cout<<'\n';
    while(q--){int z,u;std::cin>>z>>u;if(z==1){I64 x;std::cin>>x;s.assign(u,x);p.assign(u,x);}
        else std::cout<<s.query(u)<<' '<<p.query(u)<<'\n';}
}

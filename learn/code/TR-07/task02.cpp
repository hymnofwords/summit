#include <iostream>
#include "hld.hpp"
int main(){
    int n,q;std::cin>>n>>q;std::vector<std::vector<int>>g(n);
    for(int v=1;v<n;++v){int p;std::cin>>p;g[p].push_back(v);g[v].push_back(p);}
    HLD t(g);
    std::vector<I64>a(n);for(auto&x:a)std::cin>>x;TreeRanges r(t,a);
    while(q--){int z,u,v;std::cin>>z>>u>>v;
        if(z==1){I64 d;std::cin>>d;r.path_add(u,v,d);}
        else std::cout<<r.path_sum(u,v)<<'\n';
    }
}
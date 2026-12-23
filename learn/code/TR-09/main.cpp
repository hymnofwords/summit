#include <iostream>
#include "advanced.hpp"
int main(){
    int n,k,q;I64 mod;std::cin>>n>>k>>q>>mod;
    std::vector<std::vector<int>>g(n),h(n);
    for(auto*gr:{&g,&h})for(int v=1;v<n;++v){int p;std::cin>>p;(*gr)[p].push_back(v);(*gr)[v].push_back(p);}
    std::vector<int>mark(k);for(auto&u:mark)std::cin>>u;
    HLD t(g);CentroidTree c(g);AdvancedPath lazy(t);MarkDistances m(c);auto [e,s]=virtual_stats(t,mark);
    std::cout<<e<<' '<<s<<' '<<isomorphic(g,h)<<'\n';
    auto r=connected_containing(g,t,mod);for(I64 x:r)std::cout<<x<<' ';
    std::cout<<'\n';
    Diameter d(g);std::cout<<d.length<<'\n';for(int x:d.ecc)std::cout<<x<<' ';
    std::cout<<'\n';
    while(q--){int z,u,v;I64 x;std::cin>>z>>u;
        if(z<=2){std::cin>>v>>x;lazy.update(u,v,z==1?Tag{true,x,0}:Tag{false,0,x});}
        else if(z==3){std::cin>>v;std::cout<<lazy.query(u,v)<<'\n';}
        else if(z==4)m.toggle(u);else std::cout<<m.query(u)<<'\n';
    }
}
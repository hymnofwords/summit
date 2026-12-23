#include <iostream>
#include "advanced.hpp"
int main(){
    int n;std::cin>>n;std::vector<std::vector<int>>g(n),h(n);
    for(auto*gr:{&g,&h})for(int i=1;i<n;++i){int u,v;std::cin>>u>>v;(*gr)[u].push_back(v);(*gr)[v].push_back(u);}
    std::cout<<(isomorphic(g,h)?"YES":"NO")<<'\n';
}
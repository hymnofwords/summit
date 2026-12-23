#include "routes.hpp"
#include <iostream>
int main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int n,m;std::cin>>n>>m;std::vector<std::tuple<int,int,I64>>e(m);for(auto &[u,v,w]:e)std::cin>>u>>v>>w;auto a=postman(n,e);std::cout<<(a?*a:-1)<<'\n';}

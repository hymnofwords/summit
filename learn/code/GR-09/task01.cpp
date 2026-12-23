#include "routes.hpp"
#include <iostream>
int main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int n,m,d;std::cin>>n>>m>>d;std::vector<Edge>e(m);for(auto &[u,v]:e)std::cin>>u>>v;std::cout<<(euler_start(n,e,d)?"YES":"NO")<<'\n';}

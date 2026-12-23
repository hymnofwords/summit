#include "routes.hpp"
#include <iostream>
int main(){std::ios::sync_with_stdio(false);std::cin.tie(nullptr);int n,m,d;std::cin>>n>>m>>d;std::vector<Edge>e(m);for(auto &[u,v]:e)std::cin>>u>>v;auto t=euler_trail(n,e,d);if(!t){std::cout<<"NO\n";return 0;}std::cout<<"YES\n";for(int u:t->vertex)std::cout<<u<<' ';std::cout<<'\n';for(int i:t->edge)std::cout<<i<<' ';std::cout<<'\n';}

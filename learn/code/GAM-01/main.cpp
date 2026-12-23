#include <iostream>
#include "game.hpp"
int main(){
 int n,m,p,d;std::cin>>n>>m>>p>>d;std::vector<int>moves(m);for(auto&x:moves)std::cin>>x;
 std::vector<U64>a(p);for(auto&x:a)std::cin>>x;
 std::vector<I64>leaves(1<<d);for(auto&x:leaves)std::cin>>x;
 auto w=subtraction(n,moves);std::vector<std::vector<int>> g(n+1);
 for(int s=0;s<=n;++s)for(int x:moves)if(x<=s)g[s].push_back(s-x);
 auto dw=game_dag(g);
 auto chosen=winning_move(n,moves,w);
 std::cout<<static_cast<int>(w[n])<<' '<<static_cast<int>(dw[n])<<' '<<chosen<<'\n';
 auto [idx,next]=nim_move(a);bool good=idx<0?nim_sum(a)==0:next<a[idx]&&((nim_sum(a)^a[idx]^next)==0);
 std::cout<<(idx>=0)<<' '<<good<<'\n'<<minimax(leaves,d)<<'\n';
}
#pragma once
#include <algorithm>
#include <cstdint>
#include <vector>
#include <utility>
#include <stdexcept>
using I64=long long;
using U64=std::uint64_t;
// [region take]
std::vector<unsigned char> subtraction(int n,const std::vector<int>& moves) {
    std::vector<unsigned char> win(n+1,0);
    for(int s=1;s<=n;++s)
        for(int move:moves)if(move<=s&&!win[s-move]){win[s]=1;break;}
    return win;
}
int winning_move(int s,const std::vector<int>& moves,const std::vector<unsigned char>& win){
    for(int x:moves)if(x<=s&&!win[s-x])return x;
    return -1;
}
// [endregion]
// [region dag]
std::vector<unsigned char> game_dag(const std::vector<std::vector<int>>& edges) {
    // Every move goes to a strictly smaller numbered state.
    std::vector<unsigned char> win(edges.size(),0);
    for(int u=0;u<static_cast<int>(edges.size());++u)
        for(int v:edges[u])if(!win[v]){win[u]=1;break;}
    return win;
}
// [endregion]
// [region tree]
I64 minimax(std::vector<I64> leaves,int depth){
    // Complete binary tree with 2^depth leaves, MAX at root.
    for(int level=depth-1;level>=0;--level){
        std::size_t n=leaves.size()/2;
        for(std::size_t i=0;i<n;++i)
            leaves[i]=level%2==0?std::max(leaves[2*i],leaves[2*i+1]):std::min(leaves[2*i],leaves[2*i+1]);
        leaves.resize(n);
    }
    return leaves[0];
}
// [endregion]
// [region nim]
U64 nim_sum(const std::vector<U64>& piles){U64 s=0;for(U64 x:piles)s^=x;return s;}
std::pair<int,U64> nim_move(const std::vector<U64>& piles){
    U64 s=nim_sum(piles);
    if(!s)return {-1,0};
    for(int i=0;i<static_cast<int>(piles.size());++i){
        U64 next=piles[i]^s;
        if(next<piles[i])return {i,next};
    }
    throw std::logic_error("unreachable");
}
// [endregion]
// [region mirror]
std::pair<int,int> mirror_reply(const std::vector<int>& partner,int played_pile,int removed){
    // Contract: paired piles had equal contents before the opponent's legal move;
    // the same subtraction is legal in both piles.
    return {partner[played_pile],removed};
}
// [endregion]

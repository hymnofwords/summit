#pragma once
#include "../TR-09/advanced.hpp"
// [region same_colour]
I64 same_colour_distance(const HLD&t,const std::vector<I64>&colour){
    std::map<I64,std::vector<int>>groups;
    for(int u:t.order)groups[colour[u]].push_back(u);
    I64 total=0;
    for(auto&[key,vertices]:groups){
        (void)key;
        total+=virtual_stats(t,vertices).second;
    }
    return total;
}
// [endregion]
// [region walk]
I64 cover_walk(const HLD&t,std::vector<int>mark){
    auto v=auxiliary(t,std::move(mark));
    I64 length=0,diameter=0;
    std::vector<I64>first(v.vertex.size()),second(v.vertex.size());
    for(int i=static_cast<int>(v.vertex.size())-1;i>=0;--i){
        diameter=std::max(diameter,first[i]+second[i]);
        int p=v.parent[i];
        if(p==-1)continue;
        length+=v.length[i];
        I64 arm=first[i]+v.length[i];
        if(arm>first[p]){second[p]=first[p];first[p]=arm;}
        else second[p]=std::max(second[p],arm);
    }
    return 2*length-diameter;
}
// [endregion]
// [region active_pairs]
struct ActivePairs{
    MarkDistances dist;
    I64 total=0;
    explicit ActivePairs(const CentroidTree&t):dist(t){}
    void toggle(int u){
        I64 contribution=dist.query(u);
        if(dist.marked[u])total-=contribution;
        else total+=contribution;
        dist.toggle(u);
    }
    I64 answer()const{return total;}
};
// [endregion]

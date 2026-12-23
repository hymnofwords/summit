#pragma once
#include <vector>
#include <functional>
#include <algorithm>
using Graph=std::vector<std::vector<int>>;
// [region matching]
struct Matching{int size;std::vector<int>left,right;};
Matching maximum_matching(const Graph&g,int nr){
    int nl=(int)g.size();Matching m{0,std::vector<int>(nl,-1),std::vector<int>(nr,-1)};
    std::vector<int>seen(nr,-1);int tick=0;
    std::function<bool(int)>aug=[&](int u){
        for(int v:g[u]){
            if(seen[v]==tick)continue;
            seen[v]=tick;
            if(m.right[v]==-1||aug(m.right[v])){
                m.left[u]=v;m.right[v]=u;return true;
            }
        }
        return false;
    };
    for(int u=0;u<nl;++u,++tick)if(aug(u))++m.size;
    return m;
}
// [endregion]
// [region witness]
struct Obstruction{std::vector<int>left,neighbours;};
Obstruction hall_witness(const Graph&g,const Matching&m){
    int nl=(int)g.size(),nr=(int)m.right.size();
    std::vector<bool>seen_left(nl),seen_right(nr);
    Obstruction out;
    for(int u=0;u<nl;++u)if(m.left[u]==-1){
        seen_left[u]=true;out.left.push_back(u);
    }
    for(std::size_t i=0;i<out.left.size();++i){
        int u=out.left[i];
        for(int v:g[u])if(!seen_right[v]){
            seen_right[v]=true;out.neighbours.push_back(v);
            int p=m.right[v];
            if(p!=-1&&!seen_left[p]){seen_left[p]=true;out.left.push_back(p);}
        }
    }
    return out;
}
// [endregion]
// [region verify]
bool valid_bottleneck(const Graph&g,int nr,const std::vector<int>&s){
    std::vector<bool>seen_left(g.size()),seen_right(nr);int neighbours=0;
    for(int u:s){
        if(u<0||u>=(int)g.size()||seen_left[u])return false;
        seen_left[u]=true;
        for(int v:g[u])if(!seen_right[v]){seen_right[v]=true;++neighbours;}
    }
    return (int)s.size()>neighbours;
}
// [endregion]

#pragma once
#include <vector>
#include <map>
#include <algorithm>
#include <memory>
#include <limits>
using I64=long long;
// [region traversal]
struct Tree {
    std::vector<int> parent,depth,tin,tout,order,heavy;
    explicit Tree(const std::vector<std::vector<int>>&g)
        :parent(g.size(),-1),depth(g.size()),tin(g.size()),tout(g.size()),heavy(g.size(),-1){
        struct Frame{int u,next;};
        std::vector<Frame>s{{0,0}};
        order.push_back(0);
        while(!s.empty()){
            auto&f=s.back();int u=f.u;
            if(f.next==static_cast<int>(g[u].size())){
                tout[u]=static_cast<int>(order.size());s.pop_back();
                int p=parent[u];
                if(p!=-1&&(heavy[p]==-1||size(u)>size(heavy[p])))heavy[p]=u;
            }else{
                int v=g[u][f.next++];
                if(v==parent[u])continue;
                parent[v]=u;depth[v]=depth[u]+1;tin[v]=static_cast<int>(order.size());
                order.push_back(v);s.push_back({v,0});
            }
        }
    }
    int size(int u)const{return tout[u]-tin[u];}
};
// [endregion]
using Queries=std::vector<std::vector<std::pair<I64,int>>>;
using Bag=std::map<I64,int>;
// [region queries]
std::vector<int> merge_queries(const Tree&t,const std::vector<I64>&key,const Queries&q,int m){
    std::vector<Bag>bag(key.size());
    std::vector<int>ans(m);
    for(int i=static_cast<int>(t.order.size())-1;i>=0;--i){
        int u=t.order[i];++bag[u][key[u]];
        for(auto [x,id]:q[u]){
            auto it=bag[u].find(x);
            ans[id]=it==bag[u].end()?0:it->second;
        }
        int p=t.parent[u];
        if(p==-1)continue;
        if(bag[p].size()<bag[u].size())bag[p].swap(bag[u]);
        for(auto [x,count]:bag[u])bag[p][x]+=count;
        bag[u].clear();
    }
    return ans;
}
// [endregion]
// [region sack]
std::vector<int> sack_distinct(const Tree&t,const std::vector<std::vector<int>>&g,
                               const std::vector<int>&colour,int c){
    struct Frame {int u,phase,next;bool keep;};
    std::vector<Frame>s{{0,0,0,false}};
    std::vector<int>freq(c),ans(g.size());int distinct=0;
    auto add=[&](int u,int delta){
        int&f=freq[colour[u]];
        if(delta==1){if(f++==0)++distinct;}
        else if(--f==0)--distinct;
    };
    auto range=[&](int u,int delta){for(int i=t.tin[u];i<t.tout[u];++i)add(t.order[i],delta);};
    while(!s.empty()){
        auto&f=s.back();int u=f.u,h=t.heavy[u];
        if(f.phase==0){
            if(f.next==static_cast<int>(g[u].size())){f.phase=1;continue;}
            int v=g[u][f.next++];
            if(t.parent[v]==u&&v!=h)s.push_back({v,0,0,false});
        }else if(f.phase==1){
            f.phase=2;
            if(h!=-1)s.push_back({h,0,0,true});
        }else{
            for(int v:g[u])if(t.parent[v]==u&&v!=h)range(v,1);
            add(u,1);ans[u]=distinct;
            if(!f.keep)range(u,-1);
            s.pop_back();
        }
    }
    return ans;
}
// [endregion]
constexpr I64 NEG=std::numeric_limits<I64>::lowest()/4;
// [region knapsack]
I64 all_sizes_knapsack(const Tree&t,const std::vector<std::vector<int>>&g,
                       const std::vector<I64>&w,int k){
    std::vector<std::vector<I64>>dp(g.size());
    I64 best=NEG;
    for(int i=static_cast<int>(t.order.size())-1;i>=0;--i){
        int u=t.order[i];dp[u]={NEG,w[u]};
        for(int v:g[u])if(t.parent[v]==u){
            int a=static_cast<int>(dp[u].size())-1,b=static_cast<int>(dp[v].size())-1;
            std::vector<I64>next(std::min(k,a+b)+1,NEG);
            for(int x=1;x<=a;++x){
                next[x]=std::max(next[x],dp[u][x]);
                for(int y=1;y<=b&&x+y<=k;++y)
                    if(dp[u][x]!=NEG&&dp[v][y]!=NEG)
                        next[x+y]=std::max(next[x+y],dp[u][x]+dp[v][y]);
            }
            dp[u].swap(next);std::vector<I64>().swap(dp[v]);
        }
        if(static_cast<int>(dp[u].size())>k)best=std::max(best,dp[u][k]);
    }
    return best;
}
// [endregion]
// [region paths]
I64 count_paths(const Tree&t,const std::vector<std::vector<int>>&g,I64 k){
    std::vector<Bag>bag(g.size());I64 ans=0;
    for(int i=static_cast<int>(t.order.size())-1;i>=0;--i){
        int u=t.order[i];bag[u][t.depth[u]]=1;
        for(int v:g[u])if(t.parent[v]==u){
            if(bag[u].size()<bag[v].size())bag[u].swap(bag[v]);
            for(auto [d,count]:bag[v]){
                auto it=bag[u].find(k+2LL*t.depth[u]-d);
                if(it!=bag[u].end())ans+=static_cast<I64>(count)*it->second;
            }
            for(auto [d,count]:bag[v])bag[u][d]+=count;
            bag[v].clear();
        }
    }
    return ans;
}
// [endregion]
// [region depth_queries]
std::vector<int> depth_queries(const Tree&t,const Queries&relative,int m){
    Queries absolute=relative;
    for(int u:t.order)for(auto&[d,id]:absolute[u]){(void)id;d+=t.depth[u];}
    std::vector<I64>keys(t.depth.begin(),t.depth.end());
    return merge_queries(t,keys,absolute,m);
}
// [endregion]

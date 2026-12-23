#pragma once
#include <vector>
#include <algorithm>
#include <queue>
#include <utility>
#include <cstdint>
#include <limits>
using Graph=std::vector<std::vector<int>>;
using I64=long long;
// [region kosaraju]
Graph reverse_graph(const Graph&g){
    Graph r(g.size());
    for(int u=0;u<(int)g.size();++u)for(int v:g[u])r[v].push_back(u);
    return r;
}
struct Components{int count;std::vector<int>id;};
Components kosaraju(const Graph&g){
    int n=(int)g.size();Graph r=reverse_graph(g);
    std::vector<bool>seen(n);std::vector<int>order;
    for(int s=0;s<n;++s)if(!seen[s]){
        std::vector<std::pair<int,std::size_t>>st{{s,0}};seen[s]=true;
        while(!st.empty()){
            auto &frame=st.back();int u=frame.first;
            if(frame.second==g[u].size()){order.push_back(u);st.pop_back();continue;}
            int v=g[u][frame.second++];
            if(!seen[v]){seen[v]=true;st.push_back({v,0});}
        }
    }
    Components c{0,std::vector<int>(n,-1)};
    for(auto it=order.rbegin();it!=order.rend();++it)if(c.id[*it]==-1){
        std::vector<int>st{*it};c.id[*it]=c.count;
        while(!st.empty()){
            int u=st.back();st.pop_back();
            for(int v:r[u])if(c.id[v]==-1){c.id[v]=c.count;st.push_back(v);}
        }
        ++c.count;
    }
    return c;
}
// [endregion]
// [region tarjan]
Components tarjan(const Graph&g){
    int n=(int)g.size(),tick=0;
    std::vector<int>disc(n,-1),low(n),active;
    std::vector<bool>on(n);
    Components c{0,std::vector<int>(n,-1)};
    for(int s=0;s<n;++s)if(disc[s]==-1){
        std::vector<std::pair<int,std::size_t>>dfs;
        auto enter=[&](int u){
            disc[u]=low[u]=tick++;on[u]=true;active.push_back(u);dfs.push_back({u,0});
        };
        enter(s);
        while(!dfs.empty()){
            auto &frame=dfs.back();int u=frame.first;
            if(frame.second<g[u].size()){
                int v=g[u][frame.second++];
                if(disc[v]==-1)enter(v);
                else if(on[v])low[u]=std::min(low[u],disc[v]);
                continue;
            }
            if(low[u]==disc[u]){
                while(true){
                    int v=active.back();active.pop_back();on[v]=false;c.id[v]=c.count;
                    if(v==u)break;
                }
                ++c.count;
            }
            dfs.pop_back();
            if(!dfs.empty()){
                int p=dfs.back().first;low[p]=std::min(low[p],low[u]);
            }
        }
    }
    // Pop order runs from sinks to sources. Reverse to topological IDs.
    for(int &u:c.id)u=c.count-1-u;
    return c;
}
// [endregion]
// [region condensation]
Graph condensation(const Graph&g,const Components&c){
    // Keep parallel arcs: correct for reachability and max DP, not path counts.
    Graph dag(c.count);
    for(int u=0;u<(int)g.size();++u)for(int v:g[u])
        if(c.id[u]!=c.id[v])dag[c.id[u]].push_back(c.id[v]);
    return dag;
}
I64 max_collect(const Graph&g,const std::vector<I64>&value){
    if(g.empty())return 0;
    auto c=kosaraju(g);auto dag=condensation(g,c);
    std::vector<I64>weight(c.count);
    for(int u=0;u<(int)g.size();++u)weight[c.id[u]]+=value[u];
    auto dp=weight;
    for(int u=c.count-1;u>=0;--u)
        for(int v:dag[u])dp[u]=std::max(dp[u],weight[u]+dp[v]);
    return *std::max_element(dp.begin(),dp.end());
}
// [endregion]
// [region connectivity]
std::pair<int,int> missing_route(const Graph&g){
    int n=(int)g.size();if(n==0)return {-1,-1};
    auto search=[&](const Graph&h){
        std::vector<bool>seen(n);std::vector<int>q{0};seen[0]=true;
        for(std::size_t i=0;i<q.size();++i)for(int v:h[q[i]])
            if(!seen[v]){seen[v]=true;q.push_back(v);}
        for(int u=0;u<n;++u)if(!seen[u])return u;
        return -1;
    };
    int v=search(g);if(v!=-1)return {0,v};
    v=search(reverse_graph(g));if(v!=-1)return {v,0};
    return {-1,-1};
}
// [endregion]
// [region functional]
struct Functional{
    std::vector<int>component,length,depth,entry,position;
};
Functional describe(const std::vector<int>&next){
    int n=(int)next.size();std::vector<int>indeg(n);
    for(int u=0;u<n;++u){++indeg[next[u]];}
    std::vector<int>q;
    for(int u=0;u<n;++u)if(!indeg[u])q.push_back(u);
    for(std::size_t i=0;i<q.size();++i){int v=next[q[i]];if(--indeg[v]==0)q.push_back(v);}
    Functional f{std::vector<int>(n,-1),std::vector<int>(n),std::vector<int>(n),
                 std::vector<int>(n,-1),std::vector<int>(n,-1)};
    int cid=0;
    for(int u=0;u<n;++u)if(indeg[u]&&f.component[u]==-1){
        std::vector<int>cycle;int v=u;
        do{f.component[v]=cid;f.entry[v]=v;f.position[v]=(int)cycle.size();cycle.push_back(v);v=next[v];}while(v!=u);
        for(int x:cycle)f.length[x]=(int)cycle.size();
        ++cid;
    }
    for(auto it=q.rbegin();it!=q.rend();++it){
        int u=*it,v=next[u];f.component[u]=f.component[v];f.entry[u]=f.entry[v];
        f.length[u]=f.length[v];f.depth[u]=f.depth[v]+1;
    }
    return f;
}
// [endregion]
// [region jumps]
struct Jumps{
    std::vector<std::vector<int>>up;
    explicit Jumps(const std::vector<int>&next):up(64,next){
        for(int j=1;j<64;++j)for(std::size_t u=0;u<next.size();++u)up[j][u]=up[j-1][up[j-1][u]];
    }
    int jump(int u,std::uint64_t k)const{
        for(int j=0;j<64;++j)if(k>>j&1)u=up[j][u];
        return u;
    }
};
I64 distance_to(const Functional&f,const Jumps&j,int u,int v){
    if(f.component[u]!=f.component[v])return -1;
    if(f.depth[v]>0){
        int d=f.depth[u]-f.depth[v];if(d<0)return -1;
        return j.jump(u,d)==v?d:-1;
    }
    int e=f.entry[u],l=f.length[u];
    return (I64)f.depth[u]+(f.position[v]-f.position[e]+l)%l;
}
// [endregion]
// [region cycle_finding]
template<class F,class T>
std::pair<std::uint64_t,std::uint64_t> floyd(F f,T x){
    T a=f(x),b=f(f(x));
    while(a!=b){a=f(a);b=f(f(b));}
    std::uint64_t mu=0,lambda=1;a=x;
    while(a!=b){a=f(a);b=f(b);++mu;}
    b=f(a);while(a!=b){b=f(b);++lambda;}
    return {mu,lambda};
}
template<class F,class T>
std::pair<std::uint64_t,std::uint64_t> brent(F f,T x){
    std::uint64_t power=1,lambda=1,mu=0;
    T a=x,b=f(x);
    while(a!=b){
        if(power==lambda){a=b;power*=2;lambda=0;}
        b=f(b);++lambda;
    }
    a=b=x;for(std::uint64_t i=0;i<lambda;++i)b=f(b);
    while(a!=b){a=f(a);b=f(b);++mu;}
    return {mu,lambda};
}
// [endregion]

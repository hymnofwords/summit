#pragma once
#include <vector>
#include <algorithm>
#include <set>
#include <tuple>
#include <limits>
using I64=long long;
constexpr int INF=std::numeric_limits<int>::max()/4;
// [region find]
struct CentroidTree {
    const std::vector<std::vector<int>>&g;
    std::vector<int>parent,size,local_parent;
    std::vector<bool>blocked;
    std::vector<std::vector<std::pair<int,int>>>anc;
    std::vector<std::vector<std::vector<int>>>groups;
    explicit CentroidTree(const std::vector<std::vector<int>>&graph)
        :g(graph),parent(g.size(),-1),size(g.size()),local_parent(g.size()),
         blocked(g.size()),anc(g.size()),groups(g.size()){build(0,-1);}
    std::vector<int> component(int start){
        std::vector<int>vertices{start};local_parent[start]=-1;
        for(std::size_t i=0;i<vertices.size();++i){
            int u=vertices[i];size[u]=1;
            for(int v:g[u])if(!blocked[v]&&v!=local_parent[u]){
                local_parent[v]=u;vertices.push_back(v);
            }
        }
        for(int i=static_cast<int>(vertices.size())-1;i>0;--i)
            size[local_parent[vertices[i]]]+=size[vertices[i]];
        return vertices;
    }
    int choose(const std::vector<int>&vertices)const{
        int m=static_cast<int>(vertices.size()),best=-1;
        for(int u:vertices){
            int largest=m-size[u];
            for(int v:g[u])if(!blocked[v]&&local_parent[v]==u)
                largest=std::max(largest,size[v]);
            if(largest<=m/2&&(best==-1||u<best))best=u;
        }
        return best;
    }
// [endregion]
// [region build]
    void build(int start,int p){
        auto vertices=component(start);
        int c=choose(vertices);
        parent[c]=p;blocked[c]=true;
        anc[c].push_back({c,0});
        for(int v:g[c])if(!blocked[v]){
            std::vector<int>d;
            std::vector<std::tuple<int,int,int>>stack{{v,c,1}};
            while(!stack.empty()){
                auto [u,prev,dist]=stack.back();stack.pop_back();
                d.push_back(dist);anc[u].push_back({c,dist});
                for(int x:g[u])if(!blocked[x]&&x!=prev)stack.push_back({x,u,dist+1});
            }
            groups[c].push_back(std::move(d));
        }
        for(int v:g[c])if(!blocked[v])build(v,c);
    }
};
// [endregion]
// [region exact]
I64 exact_paths(const CentroidTree&t,int k){
    if(k<=0||k>=static_cast<int>(t.g.size()))return 0;
    I64 ans=0;
    for(const auto&branches:t.groups){
        int m=1;for(const auto&b:branches)m+=static_cast<int>(b.size());
        if(k>=m)continue;
        std::vector<int>freq(m);freq[0]=1;
        for(const auto&b:branches){
            for(int d:b)if(d<=k)ans+=freq[k-d];
            for(int d:b)if(d<=k)++freq[d];
        }
    }
    return ans;
}
// [endregion]
// [region range]
I64 at_most(std::vector<int> d,int k){
    if(k<0)return 0;
    std::sort(d.begin(),d.end());
    I64 ans=0;int l=0,r=static_cast<int>(d.size())-1;
    while(l<r){
        if(d[l]+d[r]<=k){ans+=r-l;++l;}
        else --r;
    }
    return ans;
}
I64 range_paths(const CentroidTree&t,int lo,int hi){
    I64 ans=0;
    for(const auto&branches:t.groups){
        std::vector<int>all{0};
        for(const auto&b:branches){
            all.insert(all.end(),b.begin(),b.end());
            ans-=at_most(b,hi)-at_most(b,lo-1);
        }
        ans+=at_most(all,hi)-at_most(all,lo-1);
    }
    return ans;
}
// [endregion]
// [region marks]
struct Marks {
    const CentroidTree&t;
    std::vector<std::multiset<int>>bag;
    std::vector<bool>marked;
    explicit Marks(const CentroidTree&tree):t(tree),bag(tree.g.size()),marked(tree.g.size()){}
    void toggle(int u){
        for(auto [c,d]:t.anc[u]){
            if(!marked[u])bag[c].insert(d);
            else bag[c].erase(bag[c].find(d));
        }
        marked[u]=!marked[u];
    }
    int nearest(int u)const{
        int ans=INF;
        for(auto [c,d]:t.anc[u])if(!bag[c].empty())
            ans=std::min(ans,d+*bag[c].begin());
        return ans==INF?-1:ans;
    }
};
// [endregion]
// [region insert_only]
struct InsertMarks {
    const CentroidTree&t;std::vector<int>best;
    explicit InsertMarks(const CentroidTree&tree):t(tree),best(tree.g.size(),INF){}
    void mark(int u){for(auto [c,d]:t.anc[u])best[c]=std::min(best[c],d);}
    int nearest(int u)const{
        int ans=INF;
        for(auto [c,d]:t.anc[u])if(best[c]!=INF)ans=std::min(ans,d+best[c]);
        return ans==INF?-1:ans;
    }
};
// [endregion]

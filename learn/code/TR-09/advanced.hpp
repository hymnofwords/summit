#pragma once
#include "../TR-07/hld.hpp"
#include "../TR-08/centroid.hpp"
#include <map>
#include <queue>
#include <numeric>
// [region virtual_tree]
struct VirtualTree {
    std::vector<int> vertex,parent,length;
};
VirtualTree auxiliary(const HLD&t,std::vector<int>mark){
    auto by_pos=[&](int a,int b){return t.pos[a]<t.pos[b];};
    std::sort(mark.begin(),mark.end(),by_pos);
    mark.erase(std::unique(mark.begin(),mark.end()),mark.end());
    if(mark.empty())return {};
    std::vector<int>all=mark;
    for(std::size_t i=1;i<mark.size();++i)all.push_back(t.lca(mark[i-1],mark[i]));
    std::sort(all.begin(),all.end(),by_pos);
    all.erase(std::unique(all.begin(),all.end()),all.end());
    VirtualTree out{all,std::vector<int>(all.size(),-1),std::vector<int>(all.size())};
    std::vector<int>stack;
    auto ancestor=[&](int u,int v){return t.pos[u]<=t.pos[v]&&t.pos[v]<t.pos[u]+t.size[u];};
    for(int i=0;i<static_cast<int>(all.size());++i){
        while(!stack.empty()&&!ancestor(all[stack.back()],all[i]))stack.pop_back();
        if(!stack.empty()){
            int p=stack.back();out.parent[i]=p;out.length[i]=t.depth[all[i]]-t.depth[all[p]];
        }
        stack.push_back(i);
    }
    return out;
}
// [endregion]
// [region virtual_stats]
std::pair<I64,I64> virtual_stats(const HLD&t,std::vector<int>mark){
    std::sort(mark.begin(),mark.end());mark.erase(std::unique(mark.begin(),mark.end()),mark.end());
    auto v=auxiliary(t,mark);int k=static_cast<int>(mark.size());
    I64 edges=0,pair_sum=0;std::vector<I64>count(v.vertex.size());
    for(int i=static_cast<int>(v.vertex.size())-1;i>=0;--i){
        count[i]+=std::binary_search(mark.begin(),mark.end(),v.vertex[i]);
        if(v.parent[i]!=-1){
            edges+=v.length[i];
            pair_sum+=count[i]*(k-count[i])*v.length[i];
            count[v.parent[i]]+=count[i];
        }
    }
    return {edges,pair_sum};
}
// [endregion]
// [region tags]
struct Tag{
    bool set=false;I64 value=0,add=0;
};
Tag compose_tag(Tag old,Tag next){
    if(next.set)return next;
    old.add+=next.add;
    return old;
}
// [endregion]
// [region lazy]
struct AssignAdd {
    int n;std::vector<I64>sum;std::vector<Tag>lazy;
    explicit AssignAdd(int count):n(count),sum(4*count),lazy(4*count){}
    void apply(int p,int l,int r,Tag f){
        if(f.set)sum[p]=f.value*(r-l);
        sum[p]+=f.add*(r-l);
        lazy[p]=compose_tag(lazy[p],f);
    }
    void push(int p,int l,int r){
        if(r-l==1||(!lazy[p].set&&lazy[p].add==0))return;
        int m=(l+r)/2;apply(2*p,l,m,lazy[p]);apply(2*p+1,m,r,lazy[p]);lazy[p]={};
    }
    void update(int p,int l,int r,int a,int b,Tag f){
        if(b<=l||r<=a)return;
        if(a<=l&&r<=b){apply(p,l,r,f);return;}
        push(p,l,r);int m=(l+r)/2;
        update(2*p,l,m,a,b,f);update(2*p+1,m,r,a,b,f);sum[p]=sum[2*p]+sum[2*p+1];
    }
    I64 query(int p,int l,int r,int a,int b){
        if(b<=l||r<=a)return 0;
        if(a<=l&&r<=b)return sum[p];
        push(p,l,r);int m=(l+r)/2;
        return query(2*p,l,m,a,b)+query(2*p+1,m,r,a,b);
    }
    void update(int l,int r,Tag f){if(l<r)update(1,0,n,l,r,f);}
    I64 query(int l,int r){return l<r?query(1,0,n,l,r):0;}
};
// [endregion]
// [region advanced_path]
struct AdvancedPath {
    const HLD&t;AssignAdd seg;
    explicit AdvancedPath(const HLD&h):t(h),seg(static_cast<int>(h.parent.size())){}
    void update(int u,int v,Tag f){t.path(u,v,[&](int l,int r){seg.update(l,r,f);});}
    I64 query(int u,int v){I64 s=0;t.path(u,v,[&](int l,int r){s+=seg.query(l,r);});return s;}
};
// [endregion]
// [region centroid_sum]
struct MarkDistances{
    const CentroidTree&t;
    std::vector<I64>cnt,sum,subcnt,subsum;
    std::vector<bool>marked;
    explicit MarkDistances(const CentroidTree&tree)
        :t(tree),cnt(tree.g.size()),sum(tree.g.size()),subcnt(tree.g.size()),
         subsum(tree.g.size()),marked(tree.g.size()){}
    void toggle(int u){
        int delta=marked[u]?-1:1;marked[u]=!marked[u];
        const auto&a=t.anc[u];
        for(std::size_t i=0;i<a.size();++i){
            auto [c,d]=a[i];cnt[c]+=delta;sum[c]+=static_cast<I64>(delta)*d;
            if(i+1<a.size()){
                int child=a[i+1].first;subcnt[child]+=delta;subsum[child]+=static_cast<I64>(delta)*d;
            }
        }
    }
    I64 query(int u)const{
        I64 answer=0;const auto&a=t.anc[u];
        for(std::size_t i=0;i<a.size();++i){
            auto [c,d]=a[i];answer+=sum[c]+cnt[c]*d;
            if(i+1<a.size()){
                int child=a[i+1].first;answer-=subsum[child]+subcnt[child]*d;
            }
        }
        return answer;
    }
};
// [endregion]
// [region distances]
std::pair<std::vector<int>,std::vector<int>> bfs_tree(const std::vector<std::vector<int>>&g,int start){
    std::vector<int>d(g.size(),-1),p(g.size(),-1),q{start};d[start]=0;
    for(std::size_t i=0;i<q.size();++i){
        int u=q[i];for(int v:g[u])if(d[v]==-1){d[v]=d[u]+1;p[v]=u;q.push_back(v);}
    }
    return {d,p};
}
int farthest(const std::vector<int>&d){return static_cast<int>(std::max_element(d.begin(),d.end())-d.begin());}
struct Diameter{
    int a,b,length;std::vector<int>centre,ecc;
    explicit Diameter(const std::vector<std::vector<int>>&g){
        a=farthest(bfs_tree(g,0).first);auto [da,p]=bfs_tree(g,a);b=farthest(da);
        auto db=bfs_tree(g,b).first;length=da[b];
        std::vector<int>path;for(int v=b;v!=-1;v=p[v])path.push_back(v);
        centre.push_back(path[length/2]);if(length%2)centre.push_back(path[length/2+1]);
        std::sort(centre.begin(),centre.end());ecc.resize(g.size());
        for(std::size_t u=0;u<g.size();++u)ecc[u]=std::max(da[u],db[u]);
    }
};
// [endregion]
// [region iso]
using Dictionary=std::map<std::vector<int>,int>;
int rooted_id(const std::vector<std::vector<int>>&g,int root,Dictionary&dict){
    std::vector<int>p(g.size(),-1),order{root},id(g.size());
    for(std::size_t i=0;i<order.size();++i){
        int u=order[i];for(int v:g[u])if(v!=p[u]){p[v]=u;order.push_back(v);}
    }
    for(int i=static_cast<int>(order.size())-1;i>=0;--i){
        int u=order[i];std::vector<int>children;
        for(int v:g[u])if(p[v]==u)children.push_back(id[v]);
        std::sort(children.begin(),children.end());
        auto [it,inserted]=dict.emplace(std::move(children),static_cast<int>(dict.size()));
        (void)inserted;id[u]=it->second;
    }
    return id[root];
}
bool isomorphic(const std::vector<std::vector<int>>&g,const std::vector<std::vector<int>>&h){
    if(g.size()!=h.size())return false;
    Dictionary dict;Diameter a(g),b(h);std::vector<int>x,y;
    for(int u:a.centre)x.push_back(rooted_id(g,u,dict));
    for(int u:b.centre)y.push_back(rooted_id(h,u,dict));
    std::sort(x.begin(),x.end());std::sort(y.begin(),y.end());return x==y;
}
// [endregion]
// [region reroot]
std::vector<I64> connected_containing(const std::vector<std::vector<int>>&g,const HLD&t,I64 mod){
    int n=static_cast<int>(g.size());
    std::vector<I64>down(n,1%mod),up(n),ans(n);
    for(int i=n-1;i>=0;--i){
        int u=t.order[i];
        for(int v:g[u])if(t.parent[v]==u)down[u]=down[u]*((1+down[v])%mod)%mod;
    }
    for(int u:t.order){
        int d=static_cast<int>(g[u].size());std::vector<I64>pref(d+1,1%mod),suff(d+1,1%mod),factor(d);
        for(int i=0;i<d;++i){
            int v=g[u][i];factor[i]=(1+(v==t.parent[u]?up[u]:down[v]))%mod;
            pref[i+1]=pref[i]*factor[i]%mod;
        }
        for(int i=d-1;i>=0;--i)suff[i]=suff[i+1]*factor[i]%mod;
        ans[u]=pref[d];
        for(int i=0;i<d;++i){int v=g[u][i];if(t.parent[v]==u)up[v]=pref[i]*suff[i+1]%mod;}
    }
    return ans;
}
// [endregion]

#pragma once
#include <vector>
#include <algorithm>
#include <utility>
using I64=long long;
// [region sizes]
struct HLD {
    std::vector<int> parent,depth,size,heavy,head,pos,order;
    explicit HLD(const std::vector<std::vector<int>>&g,int root=0)
        :parent(g.size(),-1),depth(g.size()),size(g.size(),1),heavy(g.size(),-1),
         head(g.size()),pos(g.size()){
        std::vector<int> visit{root};
        for(std::size_t i=0;i<visit.size();++i){
            int u=visit[i];
            for(int v:g[u])if(v!=parent[u]){
                parent[v]=u;depth[v]=depth[u]+1;visit.push_back(v);
            }
        }
        for(int i=static_cast<int>(visit.size())-1;i>=0;--i){
            int u=visit[i];
            for(int v:g[u])if(parent[v]==u){
                size[u]+=size[v];
                if(heavy[u]==-1||size[v]>size[heavy[u]])heavy[u]=v;
            }
        }
        decompose(g,root);
    }
// [endregion]
// [region positions]
    void decompose(const std::vector<std::vector<int>>&g,int root){
        std::vector<std::pair<int,int>>stack{{root,root}};
        while(!stack.empty()){
            auto [u,h]=stack.back();stack.pop_back();
            head[u]=h;pos[u]=static_cast<int>(order.size());order.push_back(u);
            for(auto it=g[u].rbegin();it!=g[u].rend();++it){
                int v=*it;
                if(parent[v]==u&&v!=heavy[u])stack.push_back({v,v});
            }
            if(heavy[u]!=-1)stack.push_back({heavy[u],h});
        }
    }
    std::pair<int,int> subtree(int u)const{return {pos[u],pos[u]+size[u]};}
// [endregion]
// [region path]
    template<class F>void path(int u,int v,F f,bool edges=false)const{
        while(head[u]!=head[v]){
            if(depth[head[u]]<depth[head[v]])std::swap(u,v);
            f(pos[head[u]],pos[u]+1);
            u=parent[head[u]];
        }
        if(depth[u]>depth[v])std::swap(u,v);
        int l=pos[u]+static_cast<int>(edges),r=pos[v]+1;
        if(l<r)f(l,r);
    }
// [endregion]
// [region lca]
    int lca(int u,int v)const{
        while(head[u]!=head[v]){
            if(depth[head[u]]<depth[head[v]])std::swap(u,v);
            u=parent[head[u]];
        }
        return depth[u]<depth[v]?u:v;
    }
};
// [endregion]
// [region flatten]
std::vector<I64> flatten(const HLD&t,const std::vector<I64>&a){
    std::vector<I64>b(a.size());for(int u:t.order)b[t.pos[u]]=a[u];
    return b;
}
// [endregion]
// [region segment]
struct Seg {
    int n;std::vector<I64>sum,lazy;
    explicit Seg(const std::vector<I64>&a)
        :n(static_cast<int>(a.size())),sum(4*a.size()),lazy(4*a.size()){
        build(1,0,n,a);
    }
    void build(int p,int l,int r,const std::vector<I64>&a){
        if(r-l==1){sum[p]=a[l];return;}
        int m=l+(r-l)/2;build(2*p,l,m,a);build(2*p+1,m,r,a);pull(p);
    }
    void pull(int p){sum[p]=sum[2*p]+sum[2*p+1];}
    void apply(int p,int l,int r,I64 d){sum[p]+=d*(r-l);lazy[p]+=d;}
    void push(int p,int l,int r){
        if(r-l==1||lazy[p]==0)return;
        int m=l+(r-l)/2;apply(2*p,l,m,lazy[p]);apply(2*p+1,m,r,lazy[p]);lazy[p]=0;
    }
    void add(int p,int l,int r,int a,int b,I64 d){
        if(b<=l||r<=a)return;
        if(a<=l&&r<=b){apply(p,l,r,d);return;}
        push(p,l,r);int m=l+(r-l)/2;
        add(2*p,l,m,a,b,d);add(2*p+1,m,r,a,b,d);pull(p);
    }
    I64 query(int p,int l,int r,int a,int b){
        if(b<=l||r<=a)return 0;
        if(a<=l&&r<=b)return sum[p];
        push(p,l,r);int m=l+(r-l)/2;
        return query(2*p,l,m,a,b)+query(2*p+1,m,r,a,b);
    }
    void add(int l,int r,I64 d){if(l<r)add(1,0,n,l,r,d);}
    I64 query(int l,int r){return l<r?query(1,0,n,l,r):0;}
};
// [endregion]
// [region operations]
struct TreeRanges{
    const HLD&t;Seg seg;
    TreeRanges(const HLD&h,const std::vector<I64>&a):t(h),seg(flatten(h,a)){}
    void path_add(int u,int v,I64 d,bool edges=false){
        t.path(u,v,[&](int l,int r){seg.add(l,r,d);},edges);
    }
    I64 path_sum(int u,int v,bool edges=false){
        I64 ans=0;t.path(u,v,[&](int l,int r){ans+=seg.query(l,r);},edges);return ans;
    }
    void subtree_add(int u,I64 d){auto [l,r]=t.subtree(u);seg.add(l,r,d);}
    I64 subtree_sum(int u){auto [l,r]=t.subtree(u);return seg.query(l,r);}
};
// [endregion]

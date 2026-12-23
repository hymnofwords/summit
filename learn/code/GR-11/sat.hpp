#pragma once
#include <vector>
#include <optional>
#include <algorithm>
#include <array>
#include <cstdlib>
// [region literal]
int lit(int variable,bool value){return 2*variable+static_cast<int>(value);}
int neg(int a){return a^1;}
int signed_literal(int a){return lit(std::abs(a)-1,a>0);}
// [endregion]
// [region scc]
std::vector<int> scc(const std::vector<std::vector<int>>&g,const std::vector<std::vector<int>>&rev){
    int n=static_cast<int>(g.size());
    std::vector<bool>seen(n);std::vector<int>order;
    struct Frame{int u,next;};
    for(int root=0;root<n;++root)if(!seen[root]){
        std::vector<Frame>stack{{root,0}};seen[root]=true;
        while(!stack.empty()){
            auto&f=stack.back();int u=f.u;
            if(f.next==static_cast<int>(g[u].size())){
                order.push_back(u);stack.pop_back();continue;
            }
            int v=g[u][f.next++];
            if(!seen[v]){seen[v]=true;stack.push_back({v,0});}
        }
    }
    std::vector<int>comp(n,-1);int id=0;
    for(int i=n-1;i>=0;--i){
        int root=order[i];if(comp[root]!=-1)continue;
        std::vector<int>stack{root};comp[root]=id;
        while(!stack.empty()){
            int u=stack.back();stack.pop_back();
            for(int v:rev[u])if(comp[v]==-1){comp[v]=id;stack.push_back(v);}
        }
        ++id;
    }
    return comp;
}
// [endregion]
// [region clauses]
struct TwoSat{
    int n;
    std::vector<std::vector<int>>g,rev;
    explicit TwoSat(int variables):n(variables),g(2*n),rev(2*n){}
    void edge(int a,int b){g[a].push_back(b);rev[b].push_back(a);}
    void clause(int a,int b){edge(neg(a),b);edge(neg(b),a);}
    void implies(int a,int b){clause(neg(a),b);}
    void force(int a){clause(a,a);}
    void forbid(int a,int b){clause(neg(a),neg(b));}
// [endregion]
// [region solve]
    std::optional<std::vector<bool>>solve()const{
        auto comp=scc(g,rev);std::vector<bool>a(n);
        for(int u=0;u<n;++u){
            int f=lit(u,false),t=lit(u,true);
            if(comp[f]==comp[t])return std::nullopt;
            a[u]=comp[t]>comp[f];
        }
        return a;
    }
};
// [endregion]
// [region verify]
template<std::size_t K>
bool check_formula(const std::vector<std::array<int,K>>&clauses,const std::vector<bool>&a){
    for(const auto&clause:clauses){
        bool ok=false;
        for(int x:clause)if(a[std::abs(x)-1]==(x>0))ok=true;
        if(!ok)return false;
    }
    return true;
}
// [endregion]
// [region dpll]
using ThreeClauses=std::vector<std::array<int,3>>;
bool propagate(const ThreeClauses&f,std::vector<int>&a){
    bool changed=true;
    while(changed){
        changed=false;
        for(const auto&clause:f){
            int unknown=0,last=0;bool satisfied=false;
            for(int x:clause){
                int v=a[std::abs(x)-1];
                if(v==-1){++unknown;last=x;}
                else if(v==(x>0))satisfied=true;
            }
            if(satisfied)continue;
            if(unknown==0)return false;
            if(unknown==1){a[std::abs(last)-1]=(last>0);changed=true;}
        }
    }
    return true;
}
std::optional<std::vector<bool>>dpll(const ThreeClauses&f,std::vector<int>a){
    if(!propagate(f,a))return std::nullopt;
    auto it=std::find(a.begin(),a.end(),-1);
    if(it==a.end())return std::vector<bool>(a.begin(),a.end());
    int u=static_cast<int>(it-a.begin());
    a[u]=0;if(auto result=dpll(f,a))return result;
    a[u]=1;return dpll(f,a);
}
// [endregion]

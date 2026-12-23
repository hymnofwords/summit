#pragma once
#include <vector>
#include <limits>
#include <algorithm>
#include <optional>
using I64=long long;
using Matrix=std::vector<std::vector<I64>>;
struct Assignment{
    I64 cost;
    std::vector<int>column;
    std::vector<I64>row_potential,column_potential;
};
// [region hungarian]
std::optional<Assignment> hungarian(const Matrix&a){
    int n=(int)a.size();
    if(n==0)return Assignment{0,{},{},{}};
    int m=(int)a[0].size();if(n>m)return std::nullopt;
    constexpr I64 INF=std::numeric_limits<I64>::max()/4;
    std::vector<I64>u(n+1),v(m+1);
    std::vector<int>p(m+1),way(m+1);
    // Feasible potentials even for negative costs.
    for(int i=1;i<=n;++i)u[i]=*std::min_element(a[i-1].begin(),a[i-1].end());
    for(int i=1;i<=n;++i){
        p[0]=i;int j0=0;
        std::vector<I64>slack(m+1,INF);
        std::vector<bool>used(m+1);
        do{
            used[j0]=true;int i0=p[j0],j1=0;I64 delta=INF;
            for(int j=1;j<=m;++j)if(!used[j]){
                I64 cur=a[i0-1][j-1]-u[i0]-v[j];
                if(cur<slack[j]){slack[j]=cur;way[j]=j0;}
                if(slack[j]<delta){delta=slack[j];j1=j;}
            }
            for(int j=0;j<=m;++j){
                if(used[j]){u[p[j]]+=delta;v[j]-=delta;}
                else slack[j]-=delta;
            }
            j0=j1;
        }while(p[j0]!=0);
        do{
            int j1=way[j0];p[j0]=p[j1];j0=j1;
        }while(j0!=0);
    }
    Assignment out{0,std::vector<int>(n,-1),
        std::vector<I64>(u.begin()+1,u.end()),std::vector<I64>(v.begin()+1,v.end())};
    for(int j=1;j<=m;++j)if(p[j])out.column[p[j]-1]=j-1;
    for(int i=0;i<n;++i)out.cost+=a[i][out.column[i]];
    return out;
}
// [endregion]
// [region certificate]
bool valid_certificate(const Matrix&a,const Assignment&x){
    int n=(int)a.size();if(n==0)return x.cost==0&&x.column.empty();
    int m=(int)a[0].size();
    if((int)x.column.size()!=n||(int)x.row_potential.size()!=n||
        (int)x.column_potential.size()!=m)return false;
    std::vector<bool>used(m);I64 cost=0,dual=0;
    for(int i=0;i<n;++i){
        int j=x.column[i];if(j<0||j>=m||used[j])return false;used[j]=true;
        cost+=a[i][j];dual+=x.row_potential[i];
        if(x.row_potential[i]+x.column_potential[j]!=a[i][j])return false;
        for(int k=0;k<m;++k)if(x.row_potential[i]+x.column_potential[k]>a[i][k])return false;
    }
    for(int j=0;j<m;++j){
        I64 v=x.column_potential[j];
        if(v>0||(!used[j]&&v!=0))return false;
        dual+=v;
    }
    return cost==x.cost&&cost==dual;
}
// [endregion]
// [region max_assignment]
std::optional<Assignment> maximum_assignment(Matrix a){
    for(auto &row:a)for(I64 &x:row)x=-x;
    auto ans=hungarian(a);
    if(ans){
        ans->cost=-ans->cost;
        for(I64 &x:ans->row_potential)x=-x;
        for(I64 &x:ans->column_potential)x=-x;
    }
    // For maximum cost these potentials provide an upper bound.
    return ans;
}
// [endregion]

#include <iostream>
#include <vector>
#include <set>
#include <map>
#include <functional>
#include <algorithm>
int mex(const std::set<int>&s){int x=0;while(s.count(x))++x;return x;}
int main(){
    int n,m,k,st,p,s,d;std::cin>>n>>m>>k>>st>>p>>s>>d;
    std::vector<std::vector<int>>g(n);for(int i=0;i<m;++i){int u,v;std::cin>>u>>v;g[u].push_back(v);}
    std::vector<int>states(k),a(st),b(p),moves(d);for(int&x:states)std::cin>>x;for(int&x:a)std::cin>>x;for(int&x:b)std::cin>>x;for(int&x:moves)std::cin>>x;
    std::vector<int>sg(n,-1);std::function<int(int)>rec=[&](int u){if(sg[u]!=-1)return sg[u];std::set<int>opts;for(int v:g[u])opts.insert(rec(v));return sg[u]=mex(opts);};
    for(int u=0;u<n;++u)std::cout<<rec(u)<<' ';
    std::cout<<'\n';
    std::map<std::vector<int>,bool>memo;
    std::function<bool(std::vector<int>)>sumwin=[&](std::vector<int>x){auto it=memo.find(x);if(it!=memo.end())return it->second;
        for(std::size_t i=0;i<x.size();++i)for(int v:g[x[i]]){auto next=x;next[i]=v;if(!sumwin(next))return memo[x]=true;}
        return memo[x]=false;};
    std::cout<<sumwin(states)<<" 1\n";
    memo.clear();
    std::function<bool(std::vector<int>)>stairs=[&](std::vector<int>x){auto it=memo.find(x);if(it!=memo.end())return it->second;
        for(std::size_t i=0;i<x.size();++i)for(int take=1;take<=x[i];++take){auto next=x;next[i]-=take;if(i)next[i-1]+=take;if(!stairs(next))return memo[x]=true;}
        return memo[x]=false;};
    std::cout<<stairs(a)<<" 1\n";
    memo.clear();
    std::function<bool(std::vector<int>)>mis=[&](std::vector<int>x){auto it=memo.find(x);if(it!=memo.end())return it->second;bool move=false;
        for(std::size_t i=0;i<x.size();++i)for(int take=1;take<=x[i];++take){move=true;auto next=x;next[i]-=take;if(!mis(next))return memo[x]=true;}
        return memo[x]=!move;};
    std::cout<<mis(b)<<" 1\n";
    std::vector<int>sub(s+1),half(s+1);
    for(int u=1;u<=s;++u){std::set<int>opts;for(int j:moves)if(j<=u)opts.insert(sub[u-j]);sub[u]=mex(opts);opts.clear();for(int j=0;j<=u/2;++j)opts.insert(half[j]);half[u]=mex(opts);}
    std::map<std::vector<int>,int>cache;
    std::function<int(std::vector<int>)>split=[&](std::vector<int>x){std::sort(x.begin(),x.end());auto it=cache.find(x);if(it!=cache.end())return it->second;std::set<int>opt;
        for(std::size_t i=0;i<x.size();++i)for(int j=1;j<x[i]-j;++j){auto next=x;next[i]-=j;next.push_back(j);opt.insert(split(next));}
        return cache[x]=mex(opt);};
    std::cout<<sub[s]<<' '<<split({s})<<' '<<half[s]<<'\n';
}
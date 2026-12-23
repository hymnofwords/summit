#include <algorithm>
#include <iostream>
#include <map>
#include <vector>
#include <functional>
int main(){int n,m,p,d;std::cin>>n>>m>>p>>d;std::vector<int>moves(m);for(auto&x:moves)std::cin>>x;std::vector<int>a(p);for(auto&x:a)std::cin>>x;std::vector<long long>leaves(1<<d);for(auto&x:leaves)std::cin>>x;
 std::vector<int>memo(n+1,-1);std::function<int(int)>win=[&](int s){if(memo[s]!=-1)return memo[s];for(int x:moves)if(x<=s&&!win(s-x))return memo[s]=1;return memo[s]=0;};
 int chosen=-1;for(int x:moves)if(x<=n&&!win(n-x)){chosen=x;break;}
 std::map<std::vector<int>,bool>nm;std::function<bool(std::vector<int>)>nim=[&](std::vector<int>v){std::sort(v.begin(),v.end());if(auto it=nm.find(v);it!=nm.end())return it->second;
 for(int i=0;i<static_cast<int>(v.size());++i)for(int x=0;x<v[i];++x){auto next=v;next[i]=x;if(!nim(next))return nm[v]=true;}
 return nm[v]=false;};
 std::function<long long(int,int,int)>eval=[&](int l,int r,int level){if(r-l==1)return leaves[l];int mid=(l+r)/2;auto x=eval(l,mid,level+1),y=eval(mid,r,level+1);return level%2?std::min(x,y):std::max(x,y);};
 std::cout<<win(n)<<' '<<win(n)<<' '<<chosen<<'\n'<<nim(a)<<" 1\n"<<eval(0,static_cast<int>(leaves.size()),0)<<'\n';
}